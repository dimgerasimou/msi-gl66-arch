# NVIDIA runtime D3 on Linux 7.3

Temporary workaround for the dGPU (RTX 3060 Laptop) never powering off.

## Problem

Linux 7.3 starts kernel threads in an empty root filesystem. The NVIDIA driver
probes the GPU from one and fails to open its PCI `config` file in sysfs, so
it gives up on runtime D3.
`/proc/driver/nvidia/gpus/0000:01:00.0/power` then shows
`Runtime D3 status: Not supported`, or `Disabled by default`.

Seen with `nvidia-open` 620.73.04. Tracked in
[issue #1507](https://github.com/NVIDIA/open-gpu-kernel-modules/issues/1507),
with a proposed fix in
[pull request #1512](https://github.com/NVIDIA/open-gpu-kernel-modules/pull/1512)
(open as of November 2026).

## Workaround

Binding the GPU again from userspace probes it with the real root filesystem.
`nvidia-rebind.service` does that once per boot, before the display manager. It
does nothing if runtime D3 is already enabled, and refuses to unbind a GPU that
something has open.

Needs `fuser` from the `psmisc` package. The PCI address `0000:01:00.0` is set
in the script and the Makefile. The unit is ordered before `ly@tty2.service`;
change it if `ly` runs on another tty.

## Install

```sh
make install    # then reboot
make status
make uninstall
```

After a boot, `make status` should show `Result=success` and
`Runtime D3 status: Enabled (fine-grained)`. With no monitor on the NVIDIA GPU
and nothing using it, `runtime_status` becomes `suspended` after a while.

With runtime D3 enabled, something else can still keep the GPU awake. A clock
floor (`gpu_clock`, `mem_clock` in
[powerprofile](https://github.com/dimgerasimou/powerprofile)) did on this
laptop.

## If the boot hangs

Add `systemd.mask=nvidia-rebind.service` to the kernel command line, or run
`systemctl disable nvidia-rebind.service` from a live system chroot. With
Secure Boot or a unified kernel image the command line may not be editable at
boot, so keep the live USB at hand.

## Removal

Once a driver release carries the fix, run `make uninstall`, reboot, and check
that runtime D3 still shows as enabled.
