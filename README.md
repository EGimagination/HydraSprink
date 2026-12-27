# 💧 HydraSprink

**Smart sprinkler controller for any ESP32 board, up to 32 zones, with a self-hosted web UI, weather integration, OLED display support, and OTA firmware updates.**

No cloud. No app. No subscription. Just connect to the device's IP in any browser.

---

## Features

### Any Board, Any Output
- Runs on ESP32, S2, S3, C3, C5 and C6. The pin list follows the chip you compile for
- Up to 32 zones on ESP32 pins, I²C expanders (PCF8574, PCF8575, TCA9554, MCP23017) or a 74HC595 chain, in any mix
- Ready-made layouts for common relay boards from KinCony, LilyGO, Waveshare and LC Technology
- **Outputs** tab: tap a pin on the map to add a zone, set ON = LOW or HIGH per relay, pulse one relay to find it, scan the I²C bus
- Only safe pins are shown. Boot, USB, serial, memory and input-only pins are left out, with a one-line note saying which and why. A layout for a board whose maker wired a relay to one of those pins still works
- The controller checks every layout before saving, and again at boot. If it is unsafe, no pin is driven

### Groups and Run Control
- Up to 12 groups. Run a group's zones one after another or all together, from the web page, a schedule, a wired button or Home Assistant
- **Zone limit** — set how many zones may be on at once to protect the transformer. Extra zones wait their turn
- **Longest run** — a failsafe that switches off any zone left on, however it was started (180 minutes by default). A watchdog also restarts the controller if the program ever hangs, and every output is off at boot
- **Master valve or pump** — one output follows the zones, with its own on and off delays. Zones can opt out
- **Cycle and soak** — per zone, splits scheduled and group runs into short cycles so water soaks in. Other zones fill the gaps
- **Seasonal adjustment** — scale scheduled runs by a percentage, all year or month by month. 0% pauses schedules for that month

### Rain Sensor and Buttons
- Up to 4 contacts wired between a pin and GND: rain sensor, stop all, zone on/off, or run group
- A wet rain sensor skips schedules and stops scheduled watering. Runs started by a person keep going

### Home Assistant and MQTT
- Zones, groups, stop all and rain skip appear in Home Assistant by themselves (MQTT discovery)
- Works with any MQTT broker; see [Topics](#mqtt-topics)

### PIN, Backup and Phone App
- Optional PIN for the page and the API, asked once per phone or computer
- Download every setting as one file and restore it, on the same board or a replacement
- Add it to a phone's home screen for a full-screen app with its own icon
- Answers at `http://hydrasprink.local` as well as its IP address

### Zone Control
- Independently controlled relay zones, named and numbered
- Manual ON toggle per zone
- Timed runs — set any duration in minutes
- Rename zones with an explicit **Save** button — type freely, periodic refreshes never overwrite an unsaved edit. Names persist across reboots
- Stop all zones with one tap
- Timed sequence — run all zones back-to-back for a set duration each. Runs on the controller, so the browser can be closed; skip ahead at any time

### Scheduling
- Up to 64 schedules stored in flash
- Per-schedule: zone or group, start time, duration, day-of-week selection
- Edit a schedule in place, or switch it off without deleting it
- Schedules survive reboots
- Reliable 60-second trigger window — won't miss a firing if the ESP32 is briefly busy
- Timezone-aware — pick a timezone in Settings and daylight saving is handled for you, or set a fixed UTC offset
- **Rain skip** — schedules are automatically skipped when OpenWeatherMap reports **any rain** in the last hour (threshold tunable via `RAIN_SKIP_MM` in firmware). Manual and Timed Run actions from the web UI still fire (intentional overrides). Skip events are logged to Serial. A reading older than 2 hours is ignored, so losing internet after a storm does not stop watering
- Schedule rows display the current **zone names** (not generic zone numbers); rename a zone and every existing schedule + the Add Schedule dropdown updates within one poll cycle (~3 s)

### Weather Integration
- Pulls current conditions from [OpenWeatherMap](https://openweathermap.org) (free API key)
- Displays temperature, humidity, and rainfall
- Weather fetched 3 seconds after boot, then refreshed every 10 minutes
- Configurable city and country code

### OLED Display
- Optional — select display type in Settings; no reboot required to disable
- **Mini 0.91"** — 128×32 SSD1306, 3 rotating idle screens (zones, weather, network/time)
- **Standard 0.96"** — 128×64 SSD1306, 4 rotating idle screens (zones, weather, clock, schedules)
- During active watering always shows zone status regardless of rotation
- Splash screen on boot; IP address shown after WiFi connects
- More than four zones are shown page by page
- I²C pins and address (`0x3C` or `0x3D`) are set in the Outputs tab

### Settings & Persistence
- All settings stored in ESP32 flash (NVS via `Preferences`) — survive power cycles
- Wi-Fi SSID / password
- OpenWeatherMap API key, city, country
- Timezone — applied live, no reboot needed
- Imperial / metric toggle — applied live, no reboot needed
- OLED display type — saved to flash, takes effect after reboot

### Display Units
- Toggle between **Metric** (°C, mm) and **Imperial** (°F, inches) from the Settings tab
- Preference saved to the device; both the web UI and OLED respect the setting

### Web UI
- Served directly from the ESP32 — no internet connection required after initial setup
- Tabs: Zones · Weather · Schedules · Outputs · Settings · Firmware
- Mobile-friendly — tested on iPhone mini (375px); all tabs, inputs, and buttons sized for thumbs
- No iOS auto-zoom bug (inputs correctly sized to prevent Safari from zooming on focus)
- Schedule list switches to a card layout on small screens
- Dark theme with monospace accents

### OTA Firmware Updates
- Upload a compiled `.bin` directly from the Firmware tab
- Progress bar during upload
- Device reboots automatically on success

### Networking
- Connects to your Wi-Fi on boot
- Falls back to AP mode (`HydraSprink_AP`) if no credentials are stored or connection fails, and keeps retrying your Wi-Fi every minute
- NTP time sync via `pool.ntp.org` and `time.nist.gov`

### Security, and Why the Browser Says "Not Secure"
The page is served over plain HTTP, and browsers label every HTTP page "not secure". That can't be fixed in firmware: HTTPS needs a certificate that phones trust, and those are only issued for public web addresses, not for `192.168.x.x` or `.local`. A self-signed certificate would swap the label for a full-page warning.

What helps:
- Set a PIN. It isn't encrypted on its way across your network, so don't reuse one
- Add the page to your home screen. On an iPhone it then opens with no address bar
- For a real padlock, put a reverse proxy with your own domain in front of it (Home Assistant, Caddy, Nginx Proxy Manager)

Don't forward a port to it from the internet. Use Home Assistant or a VPN to reach it from outside.

---

## Hardware

| Component | Details |
|---|---|
| Microcontroller | ESP32, ESP32-S2, S3, C3, C5 or C6 (H2 has no Wi-Fi) |
| Relays | Any module or board, active-low or active-high, set per zone |
| Outputs | ESP32 pins, PCF8574 / PCF8575 / TCA9554 / MCP23017, or 74HC595 |
| OLED (optional) | SSD1306 128×32 or 128×64, I²C |
| Power | 5V via USB or regulated supply to the ESP32 |

### Board layouts included

| Chip | Layouts |
|---|---|
| ESP32 | Original 4-zone wiring, dev board with 8 or 12 relays, LC Technology X4 / X8 / X16, LilyGO T-Relay 4 / 8, KinCony KC868-A4 / A6 / A8 / A16 |
| ESP32-S3 | Dev board with 8 or 16 relays, Waveshare Relay-6CH and ETH-8DI-8RO, LilyGO T-Relay S3, KinCony KC868-A8 v3 / A16 v3 |
| S2, C3, C5, C6 | Dev board layouts |
| All | Dev board with an MCP23017 (16 zones), or blank |

Pin maps for third-party boards come from vendor and ESPHome documentation. Use **Test** on each zone before connecting valves.

### Adding your own board

Copy a line in the `PRESETS` table in `boards.h`:

```cpp
// id          name            driver     ON=LOW  zones SDA SCL  595 pins  GPIO numbers
{"my-board",  "My relay board", DRV_GPIO, true,   6,    21, 22,  NO_SR,    {16,17,18,19,25,26}},
```

For I²C boards the last list holds expander addresses instead. To ship boards already configured, set `FIRST_BOOT_PRESET` in `HydraSprink.ino` to your id.

---

## Required Libraries

Install via Arduino IDE → Library Manager:

| Library | Author |
|---|---|
| ArduinoJson | Benoit Blanchon (v6 or v7) |
| Adafruit SSD1306 | Adafruit |
| Adafruit GFX Library | Adafruit |
| PubSubClient | Nick O'Leary (or set `USE_MQTT` to 0) |

Built-in ESP32 libraries used (no install needed): `WiFi`, `WebServer`, `HTTPClient`, `Preferences`, `Update`, `Wire`, `ESPmDNS`

---

## Installation

1. Clone or download this repository.
2. Open `HydraSprink.ino` in the Arduino IDE. Keep all the `.h` files in the same folder.
3. Install the required libraries listed above.
4. Select your ESP32 board under **Tools → Board**.
5. On a C3, C5 or C6, also set **Tools → Partition Scheme → Minimal SPIFFS (1.9MB APP with OTA)**. The default scheme is too small for this build on those chips. Changing it needs one flash over USB; your settings survive.
6. Flash to the ESP32.
7. Open the web UI, go to **Outputs**, pick your board and save.

A classic ESP32 starts on the original wiring (GPIO 16–19, active-low). Every other chip drives nothing until you pick a board.

### Upgrading from v0.7.0

Wi-Fi, zone names and schedules carry over, and zones stay on GPIO 16–19. Manual ON now stops after 180 minutes; change that under **Settings → Limits and failsafe**. If you had edited `ZONE_PINS` or `ACTIVE_LOW` in the sketch, set the same pins once in the Outputs tab.

---

## First Boot

On first boot with no Wi-Fi credentials stored, the device starts in AP mode:

- **SSID:** `HydraSprink_AP`
- **IP:** `192.168.4.1`

Connect to that network, open `http://192.168.4.1` in a browser, go to **Settings → Wi-Fi and name**, enter your Wi-Fi credentials, and tap **Save & Reboot**. The device will join your network and display its assigned IP on the OLED (if connected) and the Serial monitor.

---

## Settings Reference

| Setting | Location | Triggers Reboot? |
|---|---|---|
| Wi-Fi and device name | Settings → Wi-Fi and name | Yes |
| Weather key, city, country, units | Settings → Weather | No |
| OLED Display Type | Settings → OLED Display | Yes |
| Timezone | Settings → Timezone | No — applied immediately |
| Board layout, pins, polarity | Outputs | Yes |
| I²C pins, OLED address, master valve, inputs | Outputs | Yes |
| Zone limit, longest run | Settings → Limits and failsafe | No |
| MQTT | Settings → Home Assistant and MQTT | No |
| PIN | Settings → PIN | No |
| Seasonal adjustment | Schedules | No |
| Cycle and soak | Zones → a zone's Options | No |
| Groups | Zones | No |

---

## OLED Wiring

```
ESP32           SSD1306   (pins shown for a classic ESP32)
─────           ───────
3.3V     →      VCC
GND      →      GND
GPIO 21  →      SDA
GPIO 22  →      SCL
```

Other chips use other defaults; the Settings tab shows the pins in use. If the display stays blank, try address `0x3D` in the Outputs tab.

---

## File Structure

```
HydraSprink/
├── HydraSprink.ino   — Firmware (API handlers, scheduling, weather, OLED)
├── boards.h          — Pin table for each chip, and board layouts
├── outputs.h         — Output drivers, layout checks, saving to flash
├── watering.h        — Run queue, groups, limits, master valve, cycle and soak, inputs
├── mqttlink.h        — MQTT and Home Assistant
├── auth.h            — PIN
├── html.h            — Web UI. Edit this one
├── html_gz.h         — Compressed copy that is sent to the browser
└── tools/            — pack_html.py makes html_gz.h from html.h
```

After editing `html.h`, run `python3 tools/pack_html.py`. If you forget, the controller notices and sends your uncompressed page, which just makes the build bigger.

---

## MQTT Topics

`<id>` looks like `hydrasprink/hs-a1b2c3` and is shown under **Settings → Home Assistant and MQTT**. Zones and groups count from 1.

| Topic | Payload |
|---|---|
| `<id>/status` | `online` / `offline` |
| `<id>/zone/3/state` | `ON` / `OFF` |
| `<id>/zone/3/set` | `ON`, `OFF`, or minutes |
| `<id>/group/1/set` | `ON`, `OFF`, or minutes for each zone |
| `<id>/stopall/set` | anything |
| `<id>/rain/state` | `ON` while schedules are being skipped |

---

## API

| Call | Purpose |
|---|---|
| `GET /api/board` | Chip, usable pins, drivers, layouts, current outputs |
| `GET /api/board?preset=id` | One layout, expanded |
| `POST /api/board` | Check and save a layout, then reboot. Returns 400 and the reason if refused |
| `GET /api/i2c?sda=21&scl=22` | Scan for expanders and displays |
| `POST /api/zone` | `manual`, `timer`, `stop`, `stopall`, `sequence`, `group`, `groupstop`, `skip`, `test`, `rename` |
| `POST /api/schedule` | Add a schedule, or edit one by sending its `id` |
| `POST /api/group` | Add a group, or edit one by sending its `id` |
| `GET` / `POST /api/options` | Limits, seasonal adjustment, master delays, cycle and soak |
| `GET /api/backup`, `POST /api/restore` | Every setting except passwords, the PIN and the weather key |
| `POST /api/login` | Trade the PIN for a sign-in cookie |
| `POST /api/weather` | Refresh the weather now |

---

## Version History

| Version | Summary |
|---|---|
| **v0.9.0** | Zone groups; schedules can target a group, be edited in place and switched off. Zone limit with a queue, longest-run failsafe and watchdog, master valve or pump, cycle and soak, seasonal adjustment. Rain sensor and push-button inputs. MQTT with Home Assistant discovery. PIN, backup and restore, home-screen app, `.local` address. Web page sent compressed |
| **v0.8.0** | Any ESP32 chip and up to 32 zones: per-chip pin tables, board layouts, I²C expander and 74HC595 outputs, Outputs tab with pin map. Sequence runs on the controller. Timezones with daylight saving. **Fixes:** schedules set for one day a week ran only once per boot; relays clicked ON at boot; controller stayed in setup mode after a power cut if the router was slower to start; zones ran long when the weather service was slow; old rain reading blocked watering while offline; web UI stalled up to 5 s before the clock was set; Refresh Now did nothing; the Timezone setting was missing from the UI |
| **v0.7.0** | Rain skip — schedules are automatically skipped whenever OpenWeatherMap reports any rain in the last hour (manual/timer runs unaffected); explicit **Save** button for zone renames (no more focus-snap during periodic polling, unsaved edits preserved across refreshes); OLED selector dropdown actually wired into the Settings UI (was claimed in v1.6.0 but missing); zone-name changes now flow through to the Schedules tab (table rows, mobile cards, and the Add Schedule dropdown all reflect the current name) |
| **v1.6.0** | Timezone UTC offset setting (live, no reboot); schedule reliability fix (60-second window + per-schedule fire tracking); input snap-back fix in web UI; OLED dropdown added to Settings UI; full mobile-responsive UI (iOS zoom fix, schedule card layout, 44px tap targets, single-column zones on small screens) |
| **v1.5.0** | OLED display support — Mini 0.91" (128×32) and Standard 0.96" (128×64); rotating idle screens; boot splash; IP display after WiFi connects |
| **v1.4.0** | ArduinoJson v7 compatibility fix; conditional reboot logic (unit toggle saves silently, network/API changes trigger reboot); imperial/metric toggle |
| **v1.3.0** | 4-zone relay control; schedule persistence in flash; NTP time sync; weather fetch on boot; 1-second zone timer tick |

---

## License

MIT
