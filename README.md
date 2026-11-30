# MSI GL-66 11UEK setup for Arch Linux

## `msi-ec`

[msi-ec](https://github.com/BeardOverflow/msi-ec) gives functionality for
specific hardware stuff. Fan control, leds, battery etc.

## Audio
Requires `sof-firmware` package for audio card to be discoverable.
There is a headphone/speaker combo as such only one is recognized at a time.

Microphone mute button works out of the box with `msi-ec`.
Audio mute is togglable through `msi-ec` but needs to be subscribed to audio mute events.
The systemd service `muteled` in this repo solves that problem.

## Graphics

No optimus-manager is needed since the `nvidia-open` with `nvidia-prime` works perfectly.

On Linux 7.3 the dGPU no longer powers off. [`nvidia-rtd3`](graphics/nvidia-rtd3)
in this repo works around it until the driver is fixed.

## Keyboard

All keys work properly and are registered, except fn+F8 (keyboard lighting)
This needs to be registered. `rgbkey` in this repo registers it.

OpenRGB works for controlling the keyboard. For an example on how to give toggle
functionality to `rgbkey` see my [binaries](https://github.com/dimgerasimou/binaries).

## License

This guide and the underlying projects are licensed under the GNU General Public License v3. See the LICENSE file for details.
