<h1>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/logo-dark.svg">
    <img src="assets/logo-light.svg" alt="Deckbuddy" width="420">
  </picture>
</h1>

---

> [!WARNING]
> **Deckbuddy is under active development and isn't ready for production use.**
>
> Features may be incomplete or unstable, and can change without notice. Use it for testing,
> development and tinkering only.

---

Deckbuddy is a 480×272 touch panel for your 3D printers. It connects to your
[Bambuddy](https://github.com/maziggy/bambuddy) or
[Printbuddy](https://github.com/vmhomelab/printbuddy) server over WiFi and shows printer status,
the queue, and a few actions you want while standing at the machine.

<p align="center">
  <img src="assets/home.png" alt="The Home screen: the server's name and connection, and cards for Printers, Assign, Queue and Settings" width="480">
</p>

The firmware currently builds for the Guition JC4827W543 (ESP32-S3, 4.3″ 480×272). Capacitive
(`jc4827w543c`) and resistive (`jc4827w543r`) boards share the display. The resistive board
also has a PN532 NFC reader, used on the Assign screen. Board pins and drivers are in
[boards/README.md](boards/README.md).

## Features

**Home**
- Shows the server's name (Bambuddy or Printbuddy), the connection, and how many printers are printing
- Opens Printers, Assign, Queue and Settings

**Printers**
- Lists up to 16 printers with their state and print progress
- Shows a print's progress, time left, layer, and nozzle, bed and chamber temperatures
- Pauses, resumes or stops a print
- Shows printer errors, and clears them once the print has stopped
- Marks the plate as cleared, starts the next staged job, and resumes a queue held after a failed print
- Asks how a print came out, when Bambuddy wants to know

**Spool assignment**
- Shows a printer's slots, with the spool in each and the grams left
- Assigns, changes or removes the spool in a slot
- Finds a spool by material, colour or the number written on it
- Scans NFC tags on printers and spools (OpenSpool tags with a spool id), on the resistive board
- Opens from Home, or from the spool on a printer's screen with that printer already chosen

**Queue**
- Lists the jobs for every printer: printing, next, waiting, staged or scheduled
- Starts a staged job, moves a job up or down, or removes it
- Edits a job that hasn't started:
  - a specific printer, or any of the right model
  - the slot for each filament, with a warning when the colour doesn't match
  - as soon as possible, in its current place, or after a delay of up to 30 days
  - only after a successful print, power off when done, and ask for the outcome

**Maintenance**
- Lists a printer's tasks, most urgent first, from the wrench on its screen, which counts those due or due soon
- Shows when a task was last done and how often it repeats, and marks it done

**Screen and device settings**
- Dims the screen after 30 seconds to 3 minutes (1 minute by default), or never
- Turns the screen off after 5 to 30 minutes (5 by default), or never; the touch that wakes it presses nothing
- Lights up when a printer pauses, fails or finishes, which can be switched off
- Turns the screen off at once with **Screen off now**
- Restarts into WiFi and server setup with **Reset device**, which erases nothing

**Setup and updates**
- Sets up WiFi and the server from a phone, with QR codes to scan
- Calibrates touch on the resistive board
- Updates the firmware from the panel's settings page

Buttons marked with a hand, such as Stop and Remove, need to be held, so a stray touch doesn't set them off.

## 3D printed case

The project includes a case you can print for the JC4827W543. A compartment on the back holds the
PN532 NFC reader and tilts the screen toward you.

<p align="center">
  <img src="stl/deckbuddy_enclosure.png" alt="Exploded view of the case, from the top: front bezel, green accent trim, the display board, rear case and NFC compartment" width="640">
</p>

| File | What it is |
| --- | --- |
| [deckbuddy_enclosure.3mf](stl/deckbuddy_enclosure.3mf) | Bambu Studio project with all four parts on three build plates, set up for a Bambu Lab A1 and PLA |
| [deckbuddy_front.stl](stl/deckbuddy_front.stl) | Front bezel, around the screen |
| [deckbuddy_front_trim.stl](stl/deckbuddy_front_trim.stl) | Accent trim, between the bezel and the rear case |
| [deckbuddy_back.stl](stl/deckbuddy_back.stl) | Rear case |
| [deckbuddy_nfc_pod.stl](stl/deckbuddy_nfc_pod.stl) | NFC compartment |

The case goes together with M3 and M2.5 screws and heat-set inserts.

## Build and flash

Install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html).

```bash
pio run -e jc4827w543r
pio run -e jc4827w543r -t upload
pio device monitor -b 115200
```

Use `jc4827w543c` for the capacitive board. These profiles have compile checks only; they
have not yet been run on the real JC4827 with this firmware.

On first boot the panel offers a setup network. Join it from a phone, choose WiFi, then open
the settings page and enter the Bambuddy address, API key, and printer.

## Simulator

The desktop simulator runs the 480×272 UI in an SDL2 window. On macOS, install SDL2 with
`brew install sdl2`. On Debian or Ubuntu, install `libsdl2-dev` and `libcurl4-openssl-dev`.

```bash
pio run -e sim -t exec
```

The window starts on Home. Left and right arrows change sample printer states. Click or hold
with the mouse. **Q** quits. On the
**Assign** screen **N** scans a sample printer tag and **S** a spool tag; tap a card to pick from a list.

To view a real Bambuddy, set `BAMBUDDY_URL` and `BAMBUDDY_KEY`, then:

```bash
.pio/build/sim/program --live
```

Live mode reads status and suppresses writes.

## Code

| Folder | What is in it | May use |
| --- | --- | --- |
| `src/app/` | Start-up, and which screen is drawn when | everything below |
| `src/features/` | A folder per screen or flow: home, printers, status, queue, printer_spool, maintenance, settings, setup | `ui`, `bambuddy`, `platform`, and its own folder |
| `src/ui/` | Theme, fonts, components, navigator, buttons, notices | `bambuddy`, and `platform/display.h` |
| `src/bambuddy/` | Reading Bambuddy, its commands, and the rules for sending one | itself; `platform` only in `*_esp32` files |
| `src/platform/` | Display, touch, NFC, saved settings | itself |
| `src/sim/` | The desktop simulator | everything |

- A feature never includes another one. It opens the other's screen by name: `nav_open(ScreenId::Queue)`.
- Colours, fonts and standard sizes come from `src/ui/theme.h`. Buttons, headers, page arrows, cards and the
  other repeated parts are in `src/ui/components/`.
- `*_screen.cpp` draws with LVGL, so the unit tests leave it out. `*_esp32.cpp` needs the hardware, so the
  simulator leaves it out too. `platformio.ini` picks files by these endings.
- Includes are written from `src/`: `#include "features/queue/queue_text.h"`.

`tools/check_layers.py` checks these rules, and `tools/metrics.py` measures the code.

## Tests

```bash
pio test -e test
python3 tools/check_layers.py   # which folder may include which, and styling outside the theme
```

## License

Deckbuddy is available under the [GNU Affero General Public License v3](LICENSE). Code originally
written for Bambuddy Panel remains credited under the MIT license in [NOTICE](NOTICE). Bundled
icons, fonts, and libraries have their own [licenses and credits](THIRD_PARTY.md).
