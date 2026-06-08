Yes, with caveats. Here's what you can and can't emulate usefully:

**Can emulate:**
- Full Buildroot + musl rootfs build and boot
- Application logic / display update loop
- GPS via `gpsfake` (gpsd's built-in NMEA simulator over PTY)
- IT8951 display stubbed as a framebuffer or PNG dump
- Suspend/resume userspace logic

**Can't emulate meaningfully:**
- EPDC (not implemented in QEMU)
- Real power management / actual µA sleep currents
- GPIO-controlled GPS power switching

---

## The QEMU path

Use `qemu-system-arm` with the `virt` machine + Cortex-A7 for initial bring-up. It's more reliable than the `mcimx6ul-evk` machine which has incomplete peripheral support.

```bash
xbps-install -S qemu
```

Buildroot config targeting QEMU:

```
BR2_arm=y
BR2_cortex_a7=y
BR2_TOOLCHAIN_BUILDROOT_MUSL=y
BR2_TARGET_GENERIC_GETTY_PORT="ttyAMA0"
BR2_LINUX_KERNEL=y
BR2_LINUX_KERNEL_DEFCONFIG="virt"
BR2_PACKAGE_GPSD=y
BR2_PACKAGE_GPSD_TOOLS=y    # gives you gpsfake
```

Boot it:
```bash
qemu-system-arm \
  -M virt \
  -cpu cortex-a7 \
  -m 256M \
  -kernel output/images/zImage \
  -dtb output/images/virt.dtb \
  -drive file=output/images/rootfs.ext4,format=raw \
  -append "root=/dev/vda console=ttyAMA0" \
  -nographic
```

---

## GPS emulation

`gpsfake` feeds a NMEA log file into gpsd as if it were a real device:

```bash
# grab a sample NMEA log or generate one
gpsfake -c 10 route.nmea    # 10 second cycle
```

Or generate NMEA sentences directly with a small script and push them into a PTY — `socat` works well for this.

---

## E-ink display stub

Write a tiny display driver shim that dumps the framebuffer to a PNG on each update cycle. On your dev machine you can watch the output directory for changes. When you move to real hardware, swap in the IT8951 SPI driver.

```c
// display.h - abstract interface
void display_init(void);
void display_update(uint8_t *buf, int w, int h);
void display_sleep(void);

// display_stub.c - writes PNG to /tmp/eink_frame.png
// display_it8951.c - real SPI driver for hardware
```

Compile with `-DDISPLAY_STUB` in emulation, swap at build time.

---

## Suggested progression

1. **Now**: Buildroot + QEMU, get gpsd + your app logic working
2. **Next**: Olimex EVB arrives, port to real hardware — mainly swapping display and GPS drivers
3. **Later**: Custom PCB once design is validated

Want me to put together the full Buildroot config and a skeleton application structure?
