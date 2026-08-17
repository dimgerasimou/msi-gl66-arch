BINDIR  := $(HOME)/.local/bin

.PHONY: install uninstall

install:
	install -m 0755 bin/muteled-sync $(BINDIR)/muteled-sync
	mkdir -p $(HOME)/.config/systemd/user
	install -m 0644 systemd/muteled-sync.service $(HOME)/.config/systemd/user/muteled-sync.service
	systemctl --user daemon-reload
	systemctl --user enable --now muteled-sync.service

uninstall:
	systemctl --user disable --now muteled-sync.service 2>/dev/null || true
	rm -f $(HOME)/.config/systemd/user/muteled-sync.service
	systemctl --user daemon-reload
	rm -f $(BINDIR)/muteled-sync
