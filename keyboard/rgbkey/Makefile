HWDBDIR := /etc/udev/hwdb.d
FILE    := 90-msi-gl66-rgbkey.hwdb

.PHONY: install uninstall status

install:
	@echo "==> Installing hwdb entry (scancode e00e -> KEY_PROG1)"
	@sudo install -m 0644 hwdb/$(FILE) $(HWDBDIR)/$(FILE)
	@sudo systemd-hwdb update
	@sudo udevadm trigger
	@echo "Done. Press the key and check 'xev' for XF86Launch1, or:"
	@echo "    sudo journalctl -b | grep -i 'Unknown key'"
	@echo "(should show no new hits for this key after a reboot)"

uninstall:
	@sudo rm -f $(HWDBDIR)/$(FILE)
	@sudo systemd-hwdb update
	@sudo udevadm trigger
	@echo "Removed."

status:
	@systemd-hwdb query "evdev:atkbd:dmi:*" 2>/dev/null | grep -i prog1 || echo "not applied"
