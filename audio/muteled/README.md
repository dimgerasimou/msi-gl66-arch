# muteled

Syncs the `platform::mute` LED (msi-ec) to your PipeWire default sink mute
state. Nothing else is wired to this LED at the kernel level on this
hardware, so this small always-idle listener is the only way to keep it
accurate.

It subscribes to sink events through libpulse and only calls msiecd's
`Set(mute_led, …)` over D-Bus when the mute state actually changes, so volume
changes cost nothing and no process is forked. If the sound server goes away
it exits, and the user unit restarts it.

## Install

```bash
make install
```

## Uninstall

```bash
make uninstall
```

## Notes

- Requires `msi-ec` loaded, PipeWire with `pipewire-pulse`, and the `msiecd`
  daemon from [msiecctl](https://github.com/dimgerasimou/msiecctl) (D-Bus
  activated, so it doesn't need to be running).
- Build dependencies: `libpulse` and `dbus` development files, `pkg-config`.
- Installs to `~/.local/bin`; `make install` also restarts the unit, so it
  picks up a rebuilt binary.
