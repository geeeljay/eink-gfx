OK, I have enough to spec this properly. Here's the full picture:

---

## The Power Problem

With periodic GPS fixes, the dominant consumers are:

| Component | Mode | Current |
|---|---|---|
| SoC (active) | 528MHz | ~250mW |
| SoC (deep sleep) | RTC running | ~10µA |
| GPS (acquiring) | Cold/warm start | ~20mA |
| GPS (backup) | Ephemeris retained | ~15µA |
| E-ink 10.3" | Refresh | ~26mW |
| E-ink | Static | **0µW** (bistable) |

The architecture that gets you weeks is:

```
[deep sleep] → RTC fires → wake SoC → wake GPS (hot start, <2s fix)
→ update e-ink → GPS back to backup → SoC back to deep sleep
```

At 10s active every 5 min (3.3% duty cycle), average draw is ~15-20mW. A 6000mAh LiPo gives you ~50+ days.

---

## SoC: i.MX6ULL

The only real answer for this use case. It's literally what Kindle, Kobo, and reMarkable run.

- Cortex-A7 @ 528MHz
- **EPDC** (Electrophoretic Display Controller) — native e-ink driving built into silicon
- Deep sleep to ~5µA, RTC wakeup
- Mainline Linux support (well established, `arch/arm/boot/dts/nxp/imx/imx6ul*`)
- UART, SPI, I2C all present

For bring-up without spinning a custom PCB immediately: **Olimex iMX6ULL-EVB** (~£60) or the **MYiR MYS-6ULL-IND** SOM. For production: design around the bare i.MX6ULL-2G or i.MX6ULL chip.

---

## E-ink Display: Waveshare 10.3" with IT8951

- 1872×1404, E Ink Carta
- **IT8951 controller board** handles all waveform sequencing — presents SPI/USB interface to host
- Decouples you from needing EPDC directly (though you have it anyway on i.MX6ULL)
- ~£70-80
- Kernel driver: `drivers/gpu/drm/solomon/` or the out-of-tree `it8951` driver; also `linux-it8951` on GitHub

If you want native EPDC path (no IT8951), E Ink sells panels directly or through Good Display — the **ED103TC2** (10.3") connects directly to EPDC via 39-pin flex. More work, but cleaner and lower latency.

---

## GPS: u-blox MAX-M10S

- Best-in-class power: ~1.5mA continuous, **~15µA backup**
- Hot start TTFF: **<2 seconds** — critical for your use case
- Ephemeris retained via coin cell/supercap on VBCKP pin
- UART to i.MX6ULL at 9600-115200 baud
- Use `gpsd` + `libgps` or read NMEA directly

Module options: **SparkFun GPS-19397** (breakout, easy prototyping) or bare **MAX-M10S** chip with patch antenna for final hardware.

---

## Power Management

- **BQ25895** PMIC — LiPo charging + power path, I2C programmable
- **6000-8000mAh LiPo** (physically fits a 10"+ form factor comfortably)
- i.MX6ULL internal RTC with supercap keeps time through battery swap
- Kill GPS power entirely via GPIO-controlled P-FET between fixes if you want to squeeze further

---

## Software Stack

Buildroot with musl — you know this territory:

```
BR2_TOOLCHAIN_BUILDROOT_MUSL=y
BR2_LINUX_KERNEL_CUSTOM_VERSION="6.6"  # LTS, good i.MX6ULL support
BR2_PACKAGE_GPSD=y
BR2_PACKAGE_BUSYBOX=y
```

Key kernel config:
```
CONFIG_MXC_EPDC=y          # or DRM EPDC driver
CONFIG_FB_MXS=y
CONFIG_SERIAL_IMX=y        # GPS UART
CONFIG_RTC_DRV_SNVS=y     # i.MX6ULL internal RTC for wakeup
CONFIG_PM_WAKELOCKS=y
```

Suspend/resume via:
```bash
echo mem > /sys/power/state   # SNVS deep sleep
# RTC wakeup configured via rtcwake or direct SNVS register
rtcwake -m mem -s 300         # sleep 5 minutes
```

---

## Rough BOM Summary

| Part | Cost |
|---|---|
| i.MX6ULL dev board (Olimex EVB) | ~£60 |
| Waveshare 10.3" e-ink + IT8951 | ~£75 |
| u-blox MAX-M10S module | ~£20 |
| 6000mAh LiPo | ~£15 |
| BQ25895 PMIC breakout | ~£8 |
| Misc (coin cell, passives, connectors) | ~£10 |
| **Total prototype** | **~£190** |

---

Where do you want to start — bring-up, the power management circuit, or the Linux/Buildroot config?
