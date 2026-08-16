# muteled

Syncs the `platform::mute` LED (msi-ec) to your PipeWire default sink mute
state. Nothing else is wired to this LED at the kernel level on this
hardware, so this small always-idle listener is the only way to keep it
accurate.

## Install

```bash
make install
```

Run as your normal user — it calls `sudo` internally only for the parts
that need root (group creation, binary install, udev rule). Log out/in
once after the first install so your new `ledctl` group membership applies.

## Check it's working

```bash
make status
```

## Uninstall

```bash
make uninstall
```

## Notes

- LED name assumed: `platform::mute`. Check yours with `ls /sys/class/leds/`.
- Requires `msi-ec` loaded and PipeWire (`pactl`) available.
