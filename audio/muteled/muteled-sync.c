/* See LICENSE file for copyright and license details. */

#include <dbus/dbus.h>
#include <pulse/pulseaudio.h>
#include <stdarg.h>
#include <stdio.h>

#define BUS_NAME   "org.msiecctl.Daemon"
#define OBJ_PATH   "/org/msiecctl/Daemon"
#define INTERFACE  "org.msiecctl.Daemon"
#define TIMEOUT_MS 5000

static void contextcb(pa_context *c, void *userdata);
static void query(pa_context *c);
static int  setled(int on);
static void sinkcb(pa_context *c, const pa_sink_info *i, int eol, void *userdata);
static void subscribecb(pa_context *c, pa_subscription_event_type_t t, uint32_t idx, void *userdata);
static void warn(const char *fmt, ...);

static DBusConnection *bus;
static pa_mainloop    *ml;
static int             led = -1;

static void
contextcb(pa_context *c, void *userdata)
{
	pa_operation *o;

	(void)userdata;

	switch (pa_context_get_state(c)) {
	case PA_CONTEXT_READY:
		pa_context_set_subscribe_callback(c, subscribecb, NULL);
		o = pa_context_subscribe(c, PA_SUBSCRIPTION_MASK_SINK | PA_SUBSCRIPTION_MASK_SERVER,
		                         NULL, NULL);
		if (o)
			pa_operation_unref(o);
		query(c);
		break;

	case PA_CONTEXT_FAILED:
	case PA_CONTEXT_TERMINATED:
		warn("sound server: %s", pa_strerror(pa_context_errno(c)));
		pa_mainloop_quit(ml, 1);
		break;

	default:
		break;
	}
}

static void
query(pa_context *c)
{
	pa_operation *o;

	if ((o = pa_context_get_sink_info_by_name(c, "@DEFAULT_SINK@", sinkcb, NULL)))
		pa_operation_unref(o);
}

/* Set("mute_led", "0"|"1") on msiecd, which owns the sysfs write. */
static int
setled(int on)
{
	const char  *name = "mute_led";
	const char  *value = on ? "1" : "0";
	DBusMessage *msg, *reply;
	DBusError    err;

	dbus_error_init(&err);

	if (!bus) {
		if (!(bus = dbus_bus_get(DBUS_BUS_SYSTEM, &err))) {
			warn("system bus: %s", err.message);
			dbus_error_free(&err);
			return -1;
		}
		dbus_connection_set_exit_on_disconnect(bus, FALSE);
	}

	msg = dbus_message_new_method_call(BUS_NAME, OBJ_PATH, INTERFACE, "Set");
	if (!msg || !dbus_message_append_args(msg, DBUS_TYPE_STRING, &name,
	                                      DBUS_TYPE_STRING, &value, DBUS_TYPE_INVALID)) {
		if (msg)
			dbus_message_unref(msg);
		warn("out of memory");
		return -1;
	}

	reply = dbus_connection_send_with_reply_and_block(bus, msg, TIMEOUT_MS, &err);
	dbus_message_unref(msg);

	if (!reply) {
		warn("Set(mute_led, %s): %s", value, err.message);
		dbus_error_free(&err);
		if (!dbus_connection_get_is_connected(bus)) {
			dbus_connection_unref(bus);
			bus = NULL;
		}
		return -1;
	}

	dbus_message_unref(reply);
	return 0;
}

/* Every volume step is a sink change too; only a new mute state reaches msiecd. */
static void
sinkcb(pa_context *c, const pa_sink_info *i, int eol, void *userdata)
{
	int on;

	(void)c;
	(void)userdata;

	if (eol > 0 || !i)
		return;

	on = i->mute ? 1 : 0;
	if (on != led && setled(on) == 0)
		led = on;
}

static void
subscribecb(pa_context *c, pa_subscription_event_type_t t, uint32_t idx, void *userdata)
{
	(void)idx;
	(void)userdata;

	if ((t & PA_SUBSCRIPTION_EVENT_TYPE_MASK) == PA_SUBSCRIPTION_EVENT_CHANGE)
		query(c);
}

static void
warn(const char *fmt, ...)
{
	va_list ap;

	fputs("muteled-sync: ", stderr);
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	fputc('\n', stderr);
}

/* Exits on a lost server connection; the systemd unit restarts it. */
int
main(void)
{
	pa_context *c;
	int         ret = 1;

	if (!(ml = pa_mainloop_new())
	    || !(c = pa_context_new(pa_mainloop_get_api(ml), "muteled-sync"))) {
		warn("failed to set up libpulse");
		return 1;
	}

	pa_context_set_state_callback(c, contextcb, NULL);
	if (pa_context_connect(c, NULL, PA_CONTEXT_NOFLAGS, NULL) >= 0)
		pa_mainloop_run(ml, &ret);
	else if (pa_context_get_state(c) != PA_CONTEXT_FAILED)
		warn("pa_context_connect: %s", pa_strerror(pa_context_errno(c)));

	pa_context_unref(c);
	pa_mainloop_free(ml);
	if (bus)
		dbus_connection_unref(bus);

	return ret;
}
