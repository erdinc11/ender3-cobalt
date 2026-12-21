# Ender 3 Modern 2 — Design Notes

This document explains how the Modern 2 interface is structured inside Marlin and how the browser emulator works.

## 1. Goals & constraints

- **Hardware:** Ender 3 Melzi v1.1.4, ATmega1284P @ 16 MHz, ST7920 128×64 monochrome LCD (onboard 128 KB flash, 16 KB SRAM, 4 KB EEPROM).
- **No new hardware:** the UI is rendered by the existing DOGM/U8G library over the display's serial interface.
- **Marlin stays in charge:** menu state, encoder events, EEPROM and SD access remain Marlin's own code paths.
- **Memory-aware:** the interface draws directly into the display's page buffer. There are no screen-sized framebuffers or heap-heavy layout objects; transitions reuse the existing `first_page` refresh cycle.

## 2. Rendering layers

### Text (`modern.h` / `pixel_type.h`)

- **Proportional 7 px text** for labels and descriptions.
- **Bold 9 px display cut** for titles, selections and badges.
- **14 px tabular numerals** for large readouts (jog values, progress percent, clock).
- Characters are mapped from ASCII, uppercase folded, and rendered from generated bitmaps in `pixel_type.h`.
- `Modern::center()` handles width measurement and ellipsis-free width-limit checks.

### Icons (`modern.h`)

A compact 8×8 icon atlas provides menu and status glyphs: back, move, settings, thermistor, info, SD, home, tune, folder, file, action, power, save, restore, play, pause, stop, fan A/B, clock, arrow, warning and eject.

### Transition engine (`Modern::enter()` and menu `heading()`)

- Every screen draw checks whether the current `currentScreen` or `menuIndex` changed.
- `Modern::enter()` returns a vertical shift (in pixels) that decays over a few LCD frames (large on new screen, smaller on the same screen).
- Transitions never wait or block: a changed screen interrupts the previous animation immediately. Only complete frames are pushed to the panel, so there is no tearing and no extra RAM buffer.
- Menu headings add a small wheel-like slide for the main carousel and softer slides for normal lists.

## 3. Status dashboard (`modern_dashboard.h`)

`Modern::Scene` snapshots all live state once per frame:

- mode: `IDLE`, `RUN`, `HOLD` (paused)
- SD mounted / printing from SD
- progress percent, elapsed duration, feedrate percentage, fan percent
- logical X/Y/Z positions, home/trusted state
- blink flag

### Idle state

- Draws the 56×50 generated plotter frame from `machine.h`.
- Steps through the 13-frame turntable animation ping-pong style; pen/bed are part of the static turntable rendering.
- Right side: `ENDER 3` nameplate, `READY` pill, `SD READY` / `NO CARD`, feedrate/fan metrics.
- Bottom strip: X/Y/Z pills with values. Unknown/untrusted values show `?`.

### Run / hold state

- Draws the final (working) plotter frame — an open view where the paper bed and pen carriage are drawn dynamically.
- `s.pen` maps logical X to horizontal carriage position; `s.bed` maps logical Y to the paper/bed position.
- For SD jobs: progress percent, progress bar, elapsed clock, SD icon and filename.
- For host jobs: elapsed time with an appropriate unit label.
- Pause state swaps the play icon/header for pause and keeps live data visible.

### Status messages and alerts

- Normal status text stays as the Marlin status line; the bottom axis strip is drawn only when the message is a standard one (or in the SD filename blink slot).
- Any alert or custom message replaces the axis strip so warnings are never hidden by coordinates.
- `MarlinUI::draw_status_message()` remains Marlin's own style for messages, relocated to the bottom line.

## 4. Menus (`modern_menu.h`)

Hooks into Marlin's `MenuItemBase`, `MenuEditItemBase`, `MenuItem_sdbase` and `MenuItem_confirm` draw methods.

### Main menu carousel

- The main menu uses horizontal carousel mode while idle (no active job, no open SD file).
- The focused item is a large rounded white tile with the item's 16×16 icon in dark ink.
- Neighbouring items shrink to simple icons/symbols and slide according to the encoder delta.
- Header: section title, `pos/total` counter and a tick/progress indicator.
- Footer: centered bold item label with directional chevrons.
- When a job is active, the main menu switches to the compact list style so job actions are easy to reach.

### List menus

- Each row has a selected state (full-width rounded white pill with dark text + icon) and a preview state for the previous/next row.
- `Back` rows show `BACK TO` plus the parent title.
- Rows with a value (`MenuEditItemBase` and similar) draw the label on the left and a bold value pill on the right, with a two-line stacked layout when the label is long.
- SD file/folder rows include icons (`FOLDER`, `G-CODE`), an action glyph (play) and horizontally trimmed/marquee filenames for long names.

### Edit screen

- Header: `JOG` / `ADJUST` with the icon and, for manual move, the current step in mm.
- Center card: label above a large numeric value using the tabular numeral font.
- Bottom strip:
  - For bounded settings: a progress bar whose knob tracks the encoder position relative to `maxEditValue`.
  - For manual jog: a ruler-style tick strip derived from the last digits of the actual axis value.
- Draws only in response to real redraw requests; the layout itself does not trigger edit callbacks.

### Confirmation dialogs

- Custom header with `CONFIRM` / `SD CARD` label.
- Centered bold prompt, optional filename with automatic marquee scrolling when longer than 21 characters.
- Two rounded option capsules at the bottom; the selected option is filled white with dark text.

### Info sheets

`Modern::sheet()` draws three pages:

- **Printer info** — pen illustration + machine name, `PEN PLOTTER`, bed size `235X235 MM`, `EXTRUDERS 1`, footer navigation.
- **Firmware info** — `MARLIN` banner, `SHORT_BUILD_VERSION`, build date, `WEBSITE_URL`, footer navigation.
- **Board info** — chip artwork + `MELZI`, `CREALITY`, `ATMEGA1284P`, `BAUD 115200`, `PROTO 1.0`, `PSU GENERIC`, `16 MHZ`.

The standard Marlin `menu_info`/`menu_info_board`/`menu_info_printer` items still drive navigation; only the row-rendering hook is replaced via `Modern::sheet()`.

### Boot animation (`marlinui_DOGM.cpp`)

- A 72×45 bitmap in `_Bootscreen.h` is animated using 21 poses.
- The pose table controls lift, look direction, eye aperture and arm extension.
- The bitmap is redrawn with restoring boxes and ink fills; timing uses absolute `millis()` deadlines so LCD transfer time is included.
- Final frames reveal the `ENDER 3 / PLOTTER` wordmark and underline bars.

## 5. Pin & configuration notes

- `SD_SS_PIN` is overridden to `31` in `pins_MELZI_CREALITY.h` because the generic Sanguinololu definition maps SD CS to the Melzi beeper (`27`).
- The build is a pen-plotter configuration (`TEMP_SENSOR_0 0`, `TEMP_SENSOR_BED 0`), so thermal-error paths are removed at compile time.
- `SHOW_CUSTOM_BOOTSCREEN` and `CUSTOM_STATUS_SCREEN_IMAGE` are enabled in `Configuration_adv.h`; the dashboard code replaces the standard status screen implementation.
- `CR10_STOCKDISPLAY` selects the ST7920 128×64 display path.

## 6. Design generators (`design/`)

Run from the repository root with Pillow installed:

```bash
python3 design/machine.py   # writes Marlin/Marlin/src/lcd/dogm/machine.h
python3 design/type.py      # writes Marlin/Marlin/src/lcd/dogm/pixel_type.h
```

- `machine.py` builds a 56×50 isometric plotter scene, projects boxes/paths with a simple orthographic camera and exports 13 turntable angles (12°–58°) plus the working view as packed 1-bit bitmaps (`plotter[][350]`). It can also emit a contact sheet at `.check/turn.png` when `.check/` exists.
- `type.py` builds the 5×7 base alphabet, optional heavy/hinted display glyphs and computes proportional regular/bold rows; output is packed into the `pixel_type` table used by `modern.h`.

## 7. Emulator (`emulator/`)

The browser emulator runs the **real firmware** — it is not a UI simulation.

- **CPU:** `avr8js` ATmega1284P peripheral set with 1284P-specific interrupt vectors (Timer0/1/2, USART0, SPI, EEPROM, WDT, PCINT0–3).
- **Display:** ST7920 serial protocol decoder:
  - CS = PA3, data = PC1, clock = PA1.
  - Handles sync bytes `0xF8`/`0xFA`, two-nibble command/data transfers, display on/off, address setup and GDRAM writes.
  - GDRAM model: 32×32 bytes; upper half rows at x=0, lower half at x=16, mapped to the 128×64 canvas (blue background, white high pixels).
- **EEPROM:** internal EEPROM state persisted in the browser `localStorage`; clear button fills `0xFF`.
- **SPI/SD:** `sd-test.js` attaches a read-only virtual FAT16 card to the emulated SPI bus. MBR, FAT, root directory entries and four G-code files are synthesized on demand. The jobs only contain `M75`, `G92 X… Y…` and `G4 P…` dwell commands so they animate and finish deterministically.
- **UART:** serial output at 115200 baud is captured and shown in the sidebar.
- **Input:** encoder A/B pulses on PD3/PD2 via `requestRotate(dir, pulses)`; encoder click pulls PC0 low; reboot resets the MCU and reapplies the persisted EEPROM.
- **Firmware upload:** accepts Intel HEX or raw binary, parses/loads it into flash, resets the CPU and updates the info line. The default page embeds `firmware.hex` as a string and runs it immediately.
- **Build of the bundle:** `bundle.js` is prebuilt and checked in, so the HTML pages work directly from `file://` with no server. It packs avr8js, the emulator core, the panel logic and the default firmware HEX.

### Boot timing in the emulator

The real firmware spends several seconds in SD-card initialization timeouts when no card is present (same as hardware). The emulator runs as fast as the browser allows (~4–7× real time), so the animation still feels responsive. On `sd-test.html` the virtual card avoids the no-card fallback and a job can start through the real menu flow.

## 8. Possible next steps

- Swap the plotter model for a classic 3D-printer gantry variant or add a second theme.
- Add more localized strings to the info/UI layers.
- Add an emulator screenshot/test hook for automated visual regression.
- Add a build script that regenerates both headers and firmware in one command.
