BINDIR  := /usr/local/bin
UDEVDIR := /etc/udev/rules.d
GROUP   := ledctl

.PHONY: install uninstall status

install:
	@echo "==> Creating $(GROUP) group and adding you to it"
	@getent group $(GROUP) >/dev/null || sudo groupadd --system $(GROUP)
	@sudo usermod -aG $(GROUP) $$USER

	@echo "==> Installing muteled-sync to $(BINDIR)"
	@sudo install -m 0755 bin/muteled-sync $(BINDIR)/muteled-sync

	@echo "==> Installing udev rule"
	@sudo install -m 0644 udev/90-muteled.rules $(UDEVDIR)/90-muteled.rules
	@sudo udevadm control --reload-rules
	@sudo udevadm trigger

	@echo "==> Installing user systemd service"
	@mkdir -p $$HOME/.config/systemd/user
	@install -m 0644 systemd/muteled-sync.service $$HOME/.config/systemd/user/muteled-sync.service
	@systemctl --user daemon-reload
	@systemctl --user enable --now muteled-sync.service

	@echo ""
	@echo "Done. If this is the first install, log out/in for the '$(GROUP)'"
	@echo "group membership to take effect, then check: make status"

uninstall:
	@systemctl --user disable --now muteled-sync.service 2>/dev/null || true
	@rm -f $$HOME/.config/systemd/user/muteled-sync.service
	@systemctl --user daemon-reload
	@sudo rm -f $(BINDIR)/muteled-sync
	@sudo rm -f $(UDEVDIR)/90-muteled.rules
	@sudo udevadm control --reload-rules
	@echo "Removed. ('$(GROUP)' group and your membership left in place.)"

status:
	@echo "-- LED permissions --"
	@ls -l /sys/class/leds/platform::mute/brightness 2>/dev/null || echo "LED not found"
	@echo "-- service --"
	@systemctl --user status muteled-sync.service --no-pager 2>/dev/null || echo "not running"
