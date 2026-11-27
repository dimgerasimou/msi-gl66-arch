BINDIR     := $(HOME)/.local/bin
PKG_CONFIG ?= pkg-config

CFLAGS ?= -Os
CFLAGS += -std=c11 -Wall -Wextra -Wpedantic -Wpointer-arith -Wshadow -Wstrict-prototypes \
	-Wmissing-prototypes -Wold-style-definition -Wformat=2 -Wconversion -Wsign-conversion
CPPFLAGS += $(shell $(PKG_CONFIG) --cflags libpulse dbus-1)
LDLIBS   += $(shell $(PKG_CONFIG) --libs libpulse dbus-1)

.PHONY: all clean install uninstall

all: muteled-sync

muteled-sync: muteled-sync.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -o $@ $(LDLIBS)

clean:
	rm -f muteled-sync

install: muteled-sync
	mkdir -p $(BINDIR) $(HOME)/.config/systemd/user
	install -m 0755 muteled-sync $(BINDIR)/muteled-sync
	install -m 0644 systemd/muteled-sync.service $(HOME)/.config/systemd/user/muteled-sync.service
	systemctl --user daemon-reload
	systemctl --user enable --now muteled-sync.service
	systemctl --user restart muteled-sync.service

uninstall:
	systemctl --user disable --now muteled-sync.service 2>/dev/null || true
	rm -f $(HOME)/.config/systemd/user/muteled-sync.service
	systemctl --user daemon-reload
	rm -f $(BINDIR)/muteled-sync
