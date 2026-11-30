BINDIR  := /usr/local/bin
UNITDIR := /etc/systemd/system
DEV     := 0000:01:00.0
SCRIPT  := nvidia-rtd3-rebind
UNIT    := nvidia-rebind.service

.PHONY: install uninstall status

install:
	@sudo install -Dm755 $(SCRIPT) $(BINDIR)/$(SCRIPT)
	@sudo install -Dm644 systemd/$(UNIT) $(UNITDIR)/$(UNIT)
	@sudo systemctl daemon-reload
	@sudo systemctl enable $(UNIT)
	@echo "Installed. Reboot to apply."

uninstall:
	@sudo systemctl disable $(UNIT) 2>/dev/null || true
	@sudo rm -f $(UNITDIR)/$(UNIT) $(BINDIR)/$(SCRIPT)
	@sudo systemctl daemon-reload
	@echo "Removed."

status:
	@systemctl show -p Result -p ExecMainStatus $(UNIT)
	@grep "Runtime D3 status" /proc/driver/nvidia/gpus/$(DEV)/power
	@printf "runtime_status: "; cat /sys/bus/pci/devices/$(DEV)/power/runtime_status
