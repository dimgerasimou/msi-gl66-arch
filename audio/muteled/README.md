# muteled

Syncs the `platform::mute` LED (msi-ec) to your PipeWire default sink mute
state. Nothing else is wired to this LED at the kernel level on this
hardware, so this small always-idle listener is the only way to keep it
accurate.

## Install

```bash
make install
```

## Uninstall

```bash
make uninstall
```

## Notes

- Requires `msi-ec` loaded and PipeWire (`pactl`) available and [msiecctl](https://github.com/dimgerasimou/msiecctl).
