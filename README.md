<div align="center">

# Ender 3 Modern 2

### A complete, modern UI for the stock 128×64 LCD on the Ender 3

**Marlin `bugfix-2.1.x` · Melzi v1.1.4 · ATmega1284P · ST7920 · Real firmware emulator**

![Marlin](https://img.shields.io/badge/Marlin-bugfix--2.1.x-1f6feb?style=for-the-badge)
![MCU](https://img.shields.io/badge/MCU-ATmega1284P%2016%20MHz-0a2fb0?style=for-the-badge)
![Display](https://img.shields.io/badge/LCD-ST7920%20128%C3%9764-0a2fb0?style=for-the-badge)
![Board](https://img.shields.io/badge/Board-Ender%203%20%2F%20Melzi%20v1.1.4-ff8c00?style=for-the-badge)
![Firmware](https://img.shields.io/badge/Firmware-120%2C388%20bytes-1a7f37?style=for-the-badge)
![License](https://img.shields.io/badge/License-GPL--3.0-green?style=for-the-badge)

<img src="docs/screenshots/demo.gif" alt="Ender 3 Modern 2 animated demo: boot screen, turntable plotter dashboard, carousel menu, jog screen, SD print flow and pause screen" width="760">

*Real firmware, real AVR execution — not a mockup.*

</div>

---

## What is this?

**Ender 3 Modern 2** replaces the dated stock Marlin interface on the Ender 3's small blue 128×64 LCD with a purpose-built modern interface — while staying 100% inside the original hardware.

No new screen. No new board. No Raspberry Pi. Just an **ATmega1284P**, **2 KB of LCD RAM**, and a lot of careful pixel work.

The whole package is here:

- **Flashable firmware** — `firmware.hex`, ready to upload (120,388 bytes).
- **Full Marlin source** — a Marlin `bugfix-2.1.x` fork with the Modern 2 UI wired into the real menu and status systems.
- **Browser emulator** — runs the actual firmware on a real **avr8js ATmega1284P** emulation with an ST7920 LCD, EEPROM, serial output and a virtual SD card. Open it locally, no server needed.
- **Design tools** — Python/Pillow generators for the 3D plotter animation and the custom pixel fonts.

> **Built for:** Ender 3 (original) · Melzi v1.1.4 · ATmega1284P @ 16 MHz · ST7920 128×64 LCD (`CR10_STOCKDISPLAY`).
>
> **Shipped configuration:** pen-plotter build (`TEMP_SENSOR_0 0`, `TEMP_SENSOR_BED 0`). See [Configuration](#configuration--customization) before flashing a printer that still has heaters connected.

---

## ✨ Highlights

- **Animated 3D plotter dashboard** — an isometric Ender 3 plotter with a 13-frame turntable idle animation, rendered straight from a 56×50 pixel bitmap.
- **Live job screen** — progress percentage, progress bar, elapsed time, feedrate, fan speed, SD status, and axis readouts. While plotting, the working view moves the pen carriage and the paper bed from Marlin's logical coordinates.
- **Carousel main menu** — large 16×16 pixel icons in a horizontal selection wheel, animated up/down item transitions, a page indicator with progress ticks, and a clean white pill for the selected row.
- **Custom typography** — hand-built proportional 7 px text, a heavy 9 px display cut, and 14 px tabular numerals for live values. No bitmap-font look here.
- **Beyond the stock screen** — menu rows, value pills, file/folder rows with icons, confirmation dialogs, long-filename marquee, edit screens with a bounded-value progress bar, and a ruler-style manual jog screen.
- **Animated boot sequence** — a 21-keyframe pixel-art boot animation (lifting, blinking, arms, logo reveal) that lands on `ENDER 3 / PLOTTER`.
- **Printer, firmware & board info sheets** — `Melzi · Creality · ATmega1284P`, baud rate, protocol, PSU and clock are shown on dedicated screens.
- **Smooth without double buffers** — every transition advances at complete LCD frame boundaries, so there is no tearing, no flicker and no added RAM cost.
- **Real emulator included** — watch the real boot, press the encoder, load any `.hex`/`.bin`, test the virtual SD card with four sample G-code files, and see the serial log.
- **Complete design pipeline** — tweak the model or alphabet in Python and regenerate the bitmap headers.

---

## 📺 Screen gallery

<div align="center">
<img src="docs/screenshots/preview-grid.png" alt="All nine Ender 3 Modern 2 screens in one grid" width="900">
</div>

<table>
  <tr>
    <td align="center" width="33%">
      <img src="docs/screenshots/01-boot.png" alt="Animated boot screen" width="300"><br>
      <b>1 · Boot</b><br>
      <sub>21-keyframe pixel-art boot sequence with blinking eyes, lifting arms and the final <code>ENDER 3 / PLOTTER</code> wordmark.</sub>
    </td>
    <td align="center" width="33%">
      <img src="docs/screenshots/02-ready.png" alt="Ready dashboard" width="300"><br>
      <b>2 · Ready dashboard</b><br>
      <sub>Turntable plotter animation, nameplate, <code>READY</code> pill, SD status, feedrate/fan metrics and X/Y/Z readouts.</sub>
    </td>
    <td align="center" width="33%">
      <img src="docs/screenshots/03-plotting.png" alt="Live plotting screen" width="300"><br>
      <b>3 · Live plotting</b><br>
      <sub>Working plotter view with moving pen and bed, progress %, elapsed clock, progress bar, SD icon, filename and overrides.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="33%">
      <img src="docs/screenshots/04-main-menu.png" alt="Main menu carousel" width="300"><br>
      <b>4 · Main menu carousel</b><br>
      <sub>Large icon wheel, section title, page counter and progress ticks. Only the focused item is the centre of attention.</sub>
    </td>
    <td align="center" width="33%">
      <img src="docs/screenshots/05-motion-menu.png" alt="Motion menu" width="300"><br>
      <b>5 · Motion menu</b><br>
      <sub>List menus use a white pill for the selected row, pixel icons, bold labels and chevrons for submenus.</sub>
    </td>
    <td align="center" width="33%">
      <img src="docs/screenshots/06-jog.png" alt="Jog screen" width="300"><br>
      <b>6 · Manual jog</b><br>
      <sub>Large numeric readout, step size in mm, a ruler-style tick strip and the usual Marlin manual-move behaviour.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="33%">
      <img src="docs/screenshots/07-printer-info.png" alt="Printer info sheet" width="300"><br>
      <b>7 · Printer info</b><br>
      <sub>Dedicated printer sheet with pen illustration, machine name, build area, extruder count and footer navigation.</sub>
    </td>
    <td align="center" width="33%">
      <img src="docs/screenshots/08-firmware-info.png" alt="Firmware info sheet" width="300"><br>
      <b>8 · Firmware info</b><br>
      <sub>Marlin version banner, build date and website, with the same two-stop footer navigation as the stock menu.</sub>
    </td>
    <td align="center" width="33%">
      <img src="docs/screenshots/09-board-info.png" alt="Board info sheet" width="300"><br>
      <b>9 · Board info</b><br>
      <sub>Board chip artwork with Melzi, Creality and ATmega1284P identification plus baud, protocol, PSU and clock.</sub>
    </td>
  </tr>
</table>

### Job flow & dialogs

<table>
  <tr>
    <td align="center" width="33%">
      <img src="docs/screenshots/10-sd-confirm.png" alt="Start print confirmation" width="300"><br>
      <b>Start print</b><br>
      <sub>Custom confirmation layout with <code>CANCEL</code> / <code>PRINT</code> buttons and a filename marquee for long names.</sub>
    </td>
    <td align="center" width="33%">
      <img src="docs/screenshots/11-paused.png" alt="Paused job screen" width="300"><br>
      <b>Paused job</b><br>
      <sub><code>PAUSED</code> replaces the plotting header; progress, timer and overrides stay visible.</sub>
    </td>
    <td align="center" width="33%">
      <img src="docs/screenshots/12-sd-ready.png" alt="Ready with SD card mounted" width="300"><br>
      <b>SD ready</b><br>
      <sub>With a card mounted the status pill area shows <code>SD READY</code>; otherwise <code>NO CARD</code>.</sub>
    </td>
  </tr>
</table>

---

## 🚀 Quick start

### Option A — Flash the prebuilt firmware over USB (recommended)

Requirements:

- Ender 3 with **Melzi v1.1.4** (ATmega1284P, ST7920 128×64 LCD).
- **Optiboot bootloader** (1024-byte boot area) installed on the ATmega1284P. The firmware is **120,388 bytes**, which needs the 130,048-byte application limit of an Optiboot board. On a board without Optiboot, use [Option B](#option-b--isp-programmer-no-bootloader-needed).
- CH340 USB serial port: `/dev/ttyUSB0` on Linux/macOS, `COMx` on Windows, and `avrdude` installed.

```bash
avrdude -c arduino -p m1284p -b 115200 -P /dev/ttyUSB0 \
  -U flash:w:firmware.hex:i
```

Windows example:

```powershell
avrdude -c arduino -p m1284p -b 115200 -P COM3 -U flash:w:firmware.hex:i
```

After flashing, power-cycle the printer. On first boot, just like a stock Marlin board with fresh firmware, it may ask **`EEPROM Version — Initialize EEPROM?`**:

1. Rotate the encoder to select **Reset** (the first option is usually **Ignore**).
2. Press the encoder button to confirm.
3. EEPROM is initialised and the printer comes up ready.

> **USB upload is only possible with a bootloader installed.** If your board has the stock creality firmware and no bootloader, use ISP instead.

### Option B — ISP programmer (no bootloader needed)

With a **CH341A/B** programmer wired to the 6-pin ISP header:

```bash
avrdude -c ch341a -p m1284p -U flash:w:firmware.hex:i
```

<details>
<summary>Linux note for CH341A/B</summary>

If the `spi_ch341` kernel module claims the programmer, remove it before running `avrdude`:

```bash
sudo modprobe -r spi_ch341
```

This is unrelated to the upright `ch341` serial driver used by the printer's CH340 USB port.

</details>

---

## 🛠 Build from source

The repository contains the complete modified Marlin tree.

```bash
git clone https://github.com/erdinc11/ender3-modern2.git
cd ender3-modern2/Marlin
pio run -e melzi_optiboot
```

The output lands in `Marlin/.pio/build/melzi_optiboot/firmware.hex`.

- Build environment: **PlatformIO**, env `melzi_optiboot` (`sanguino_atmega1284p`, 16 MHz, 130,048-byte app limit).
- PlatformIO will download `framework-arduino-avr` and the AVR toolchain on the first build.
- Flashing from PlatformIO uses the same Optiboot bootloader and 115200 baud (`pio run -e melzi_optiboot -t upload`).

The main configuration lives in:

- `Marlin/Marlin/Configuration.h`
- `Marlin/Marlin/Configuration_adv.h`
- `Marlin/Marlin/src/pins/sanguino/pins_MELZI_CREALITY.h`
- `Marlin/Marlin/src/lcd/dogm/modern*.h` — the Modern 2 UI itself

---

## 🎮 Try it in your browser (real emulator)

No build step and no internet connection required: open **`emulator/index.html`** directly in a modern browser.

Want the full virtual SD card demo? Open **`emulator/sd-test.html`**.

The emulator is not a fake drawing — it is a cycle-driven **ATmega1284P** running the actual `firmware.hex`:

- **avr8js** CPU core with the ATmega1284P interrupt vectors, timers, USART, SPI and EEPROM.
- **ST7920 LCD controller** decoded bit-for-bit from the serial LCD pins (`CS=PA3`, `DAT=PC1`, `CLK=PA1`).
- **Real firmware behaviour** — the EEPROM prompt appears without a saved EEPROM, menus respond to the encoder, jobs run through Marlin's own G-code queue.
- **EEPROM persistence** — saved in `localStorage`; use **Clear EEPROM (0xFF)** to wipe it.
- **Firmware upload** — drop any ATmega1284P `.hex` or `.bin` into the file picker and it is emulated immediately.
- **Serial output** — live 115200-baud log shown in the sidebar.
- **Virtual SD card** (`sd-test.html`) — a read-only FAT16 image served over the emulated SPI bus with four sample G-code jobs (`ORBIT`, `SQUARE`, `LEAVES`, `ARCH`) so you can practice the whole print flow without a card.

### Emulator controls

| Input | Action |
|:---|:---|
| `↑` / `←` | Previous item / decrease value |
| `↓` / `→` | Next item / increase value |
| `Enter` / `Space` | Encoder click |
| `R` | Reboot the emulated MCU |
| On-screen buttons | `▲ Previous`, `▼ Next`, `● Click`, `⟲ REBOOT` |

First launch tip: wait for the boot animation (~a few seconds), then on the **EEPROM Version** prompt press `▼` to select **Reset** and `Enter` to click.

---

## 📋 Real-printer controls & first setup

| Action | Control |
|:---|:---|
| Move selection / adjust value | Rotate the encoder wheel |
| Open menu / confirm / edit | Press the encoder button |
| Go back / up a level | Select the top **Back** row |
| Main menu from the dashboard | Press the encoder button |
| Manual move | `Main Menu → Motion → Move Axis → X / Y / Z` |
| Print from SD | `Main Menu → Select from SD → file → Print` |

- The main dashboard is the Marlin status screen; alerts and status messages temporarily replace the axis readouts at the bottom.
- While idle, the plotter turntable animation scrolls automatically.
- During a print, the working plotter view reflects logical axis positions and progress.
- The LCD is bright blue with white pixels (the classic ST7920 COB look); the exact tint depends on the physical display.

---

## 🔧 Configuration & customization

### Key settings in this build

| Setting | Value | Purpose |
|:---|:---|:---|
| `MOTHERBOARD` | `BOARD_MELZI_CREALITY` | Ender 3 / Melzi v1.1.4 |
| `CR10_STOCKDISPLAY` | enabled | ST7920 128×64 LCM display |
| `CUSTOM_BOOTSCREEN` path | `_Bootscreen.h` + `marlinui_DOGM.cpp` | 72×45 animated boot logo |
| `TEMP_SENSOR_0` / `TEMP_SENSOR_BED` | `0` | Pen-plotter build; no hotend/bed thermistors |
| `EXTRUDERS` | `1` | Required by Marlin (E axis not used in plotter mode) |
| `SDSUPPORT` | enabled | SD-card G-code playback |
| `SD_SS_PIN` | `31` | **Critical Melzi fix** — onboard SD card CS is PA0 (pin 31), not the generic Sanguinololu value `27` which is the beeper on Melzi |
| `X_BED_SIZE` / `Y_BED_SIZE` | `235` / `235` mm | Ender 3 build area (shown in UI and jog limits) |
| `DEFAULT_AXIS_STEPS_PER_UNIT` | `{ 80, 80, 400, 93 }` | Stock Ender 3 geometry |
| `BAUDRATE` | `115200` | USB serial speed |
| `SPEAKER` | enabled | Stock beeper behaviour |

### ⚠️ Before using on a printer with heaters

This firmware is intentionally built for a **pen plotter**: no hotend, no heated bed, no thermistors. Thermal errors are compiled out.

If you want to use the UI on a printer that still has a hotend or heated bed **and you have connected its thermistors**, first edit `Configuration.h`:

1. Set `TEMP_SENSOR_0` to your hotend thermistor number (for example `1` for 100K EPCOS) and `TEMP_SENSOR_BED` to your bed thermistor number.
2. Re-check that thermal protection settings are appropriate for your machine.
3. Rebuild and flash.

Without those sensors configured, heaters are treated as absent/unconfigured — do not run a heater-bearing machine in that state.

### Customizing the look

- **Machine name in the UI:** the boot mark is drawn in `marlinui_DOGM.cpp` (`Modern::text(..., F("ENDER 3"))`, `PLOTTER`) and the idle dashboard draws `ENDER 3` in `modern_dashboard.h`. Change the strings there.
- **Plotter animation / model:** edit `design/machine.py` (angles, frame count, model geometry) and run it to regenerate `Marlin/Marlin/src/lcd/dogm/machine.h`.
- **Fonts:** edit the glyph tables in `design/type.py` and run it to regenerate `pixel_type.h`.
- **Menu labels/icons:** `modern_menu.h` and `modern.h` contain the icon atlas, section titles and row renderer.
- **Colors:** the display is monochrome (blue/white); there is no color palette. The contrast/backlight is physical hardware.

Run the design generators from the repository root (Python 3 + Pillow):

```bash
python3 -m pip install pillow
python3 design/machine.py   # → Marlin/Marlin/src/lcd/dogm/machine.h
python3 design/type.py      # → Marlin/Marlin/src/lcd/dogm/pixel_type.h
```

---

## 🧠 How it works

Modern 2 does not bolt a separate renderer onto Marlin. It hooks into Marlin's existing `MarlinUI` and DOGM drawing paths so the **real menu system, encoder handling, EEPROM, SD reader and print job state** remain the single source of truth.

| File | Role |
|:---|:---|
| `Marlin/Marlin/src/lcd/dogm/modern.h` | Base layer: proportional text layout, bold display text, 14 px tabular numerals, 16×16 icon atlas, frame-boundary transition helper `enter()`. |
| `Marlin/Marlin/src/lcd/dogm/modern_dashboard.h` | Status dashboard: idle/run/hold scenes, turntable frame stepping, working-view carriage & bed, progress/clock/filename, metrics, axis pills and alert-message priority. |
| `Marlin/Marlin/src/lcd/dogm/modern_menu.h` | Menu system: the icon carousel, section header with page counter/ticks, selected-row white pills, value pills, file/folder rows, edit screens, confirmation screens and static sheets. |
| `Marlin/Marlin/src/lcd/dogm/modern_info.h` | Printer, firmware and board info sheets with chip and pen artwork. |
| `Marlin/Marlin/src/lcd/dogm/machine.h` | Generated 56×50 plotter frames (idle turntable + working view). |
| `Marlin/Marlin/src/lcd/dogm/pixel_type.h` | Generated proportional fonts and display numerals. |
| `Marlin/Marlin/src/lcd/dogm/status_screen_DOGM.cpp` | Replaces `draw_status_screen()` with the Modern 2 dashboard while preserving Marlin's alert/message handling. |
| `Marlin/Marlin/src/lcd/dogm/marlinui_DOGM.cpp` | Boot animation, edit screen, confirm dialogs, menu item/heading drawing hooks. |
| `Marlin/Marlin/src/pins/sanguino/pins_MELZI_CREALITY.h` | Melzi SD chip-select fix (`SD_SS_PIN 31`). |
| `Marlin/Marlin/_Bootscreen.h` | 72×45 boot bitmap used by the animated boot sequence. |
| `emulator/index.html` + `bundle.js` | Real ATmega1284P/ST7920 browser emulator with modern panel UI. |
| `emulator/sd-test.html` + `sd-test.js` | Same emulator plus a read-only virtual FAT16 SD card with four sample G-code jobs. |
| `design/machine.py` / `design/type.py` | Pillow generators for the model frames and font headers. |
| `firmware.hex` | Prebuilt 120,388-byte firmware image (Intel HEX). |

Deeper technical notes for contributors live in [`docs/DESIGN.md`](docs/DESIGN.md).

### Why the SD pin fix matters

On Melzi v1.1.4 the onboard microSD card's chip-select is **PA0 = pin 31**. Upstream Marlin `pins_SANGUINOLOLU_11.h` defines `SD_SS_PIN` as `AUX1_09` which maps to **pin 27 = PA4 = the beeper** on a Melzi. Without the override, SD init drives the beeper pin HIGH and the printer buzzes continuously. This repository keeps the override in `pins_MELZI_CREALITY.h`:

```cpp
#undef SD_SS_PIN
#define SD_SS_PIN 31
```

---

## 📁 Project structure

```text
ender3-modern2/
├── firmware.hex                    # prebuilt, flashable 120,388-byte firmware
├── README.md
├── LICENSE                         # GPL-3.0
├── docs/
│   ├── DESIGN.md                   # UI & emulator internals
│   └── screenshots/                # all 12 screens + animated demo GIF + grid
├── design/
│   ├── machine.py                  # plotter animation generator → machine.h
│   └── type.py                     # pixel fonts generator → pixel_type.h
├── emulator/
│   ├── index.html                  # firmware emulator UI
│   ├── sd-test.html                # emulator + virtual SD card demo
│   ├── sd-test.js                  # virtual FAT16 / SPI card model
│   └── bundle.js                   # avr8js core + firmware + emulator
└── Marlin/
    ├── Configuration.h             # full Marlin source tree
    ├── Configuration_adv.h
    ├── platformio.ini
    └── Marlin/src/lcd/dogm/        # Modern 2 UI lives here
```

---

## 📜 Compatibility & notes

- **Target hardware:** Ender 3 (2018) with green **Melzi v1.1.4** board, ATmega1284P @ 16 MHz, ST7920 128×64 LCD (`CR10_STOCKDISPLAY`), onboard microSD, CH340 USB-to-serial.
- **Bootloader:** USB upload requires Optiboot (or another AVR bootloader) with 115200 baud; ISP upload works without it.
- **Display:** the UI is written for the 128×64 monochrome DOGM/ST7920 path in Marlin. Other displays (TFT, 2004, OLED) would need their own drawing backend.
- **Firmware size:** 120,388 bytes; 130,048-byte Optiboot limit leaves 9,660 bytes of headroom. Without a bootloader the classic 126,976-byte app limit is tight — ISP flashing a bootloader first is recommended for a 128 KB ATmega1284P.
- **EEPROM:** first boot after flashing a new firmware may show `EEPROM Version`; choose **Reset** to initialise defaults.
- **Serial/SD:** both work through Marlin's normal paths; the emulator mirrors them for testing.
- **No cloud, no telemetry, no Wi-Fi module required.**

---

## 🙏 Credits

- **[MarlinFirmware/Marlin](https://github.com/MarlinFirmware/Marlin)** — firmware foundation (GPL-3.0), branch `bugfix-2.1.x`.
- **[avr8js](https://github.com/wokwi/avr8js)** by Uri Shaked / Wokwi — AVR emulation core used in the browser emulator (MIT).
- **Ender 3 / Melzi community** — pinouts, board references and the original SD chip-select discovery.
- Modern 2 UI, pixel fonts, plotter animation, design scripts and emulator pages — built for this project.

---

## 📄 License

The project is released under the **GNU General Public License v3.0** (see [`LICENSE`](LICENSE)), matching Marlin.

If you build something cool with it, open an issue or share it — and if this made your Ender 3 feel new again, a ⭐ helps other people find it.

<div align="center">

**Made for the blue-screen Ender 3 · 128×64 pixels is enough.**

</div>
