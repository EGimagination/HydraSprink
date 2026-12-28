# 💧 HydraSprink

**Smart sprinkler controller for any ESP32 board, up to 32 zones, with a self-hosted web UI, weather integration, OLED display support, and OTA firmware updates.**

No cloud. No app store. No subscription. Just connect to the device's address in any browser.

<p>
  <img src="docs/zones.png" width="200" alt="Zones tab with the next watering, a Skip button and groups">
  <img src="docs/weather.png" width="200" alt="Weather tab with current conditions, a joke and the forecast">
  <img src="docs/schedules.png" width="200" alt="Schedules tab with an on/off switch, Edit and Delete on each schedule">
  <img src="docs/outputs.png" width="200" alt="Outputs tab with the board layout and a map of usable pins">
</p>

<details>
<summary>On a computer</summary>
<img src="HydraSprink_Screenshot.png" width="800" alt="Zones tab on a wide screen">
</details>

**Contents:** [What's new](#whats-new-in-v0100) · [Setup](#setup) · [Set up the extras](#set-up-the-extras) · [Wiring](#wiring) · [Updating](#updating) · [Troubleshooting](#troubleshooting) · [Features](#features) · [Boards](#boards) · [Reference](#settings-reference) · [Security](#security-and-why-the-browser-says-not-secure)

---

## What's New in v0.10.0

- **Forecast rain skip:** schedules skip when rain is anywhere in the 5-day forecast. You can shorten the look-ahead or set a minimum chance
- **Skip button** on the main page: one tap skips the next 24 hours
- **5-day forecast** on the Weather page, with its own icons and a line of weather humor
- **New icons** throughout

### Added in v0.9.0

- **Any ESP32 board, up to 32 zones** on pins, I²C expanders or shift registers, picked from a pin map
- **Groups** that run zones one after another or all together
- **Schedules you can edit** and switch off, for a zone or a group
- **Protection:** a limit on zones running at once, and a longest-run failsafe
- **Master valve or pump, cycle and soak, seasonal adjustment**
- **Rain sensor and push buttons** wired straight to the board
- **Home Assistant and MQTT**, a PIN, backup and restore, and a home-screen app
- **Reliability fixes**, including one-day-a-week schedules that only ran once. See [Version History](#version-history)

> v0.10.0 compiles for all six supported chips and has been tested in simulation. Not every board layout has been tried on the real board, so use **Test** on each zone before connecting valves.

---

## Setup

### 1. What you need

| Part | Details |
|---|---|
| ESP32 board | ESP32, S2, S3, C3, C5 or C6. The H2 has no Wi-Fi, so it won't work |
| Relays | Any relay module, or a board with relays built in ([supported layouts](#boards)) |
| Valve power | Usually a 24 VAC irrigation transformer |
| Board power | 5 V over USB, or whatever your relay board takes |
| Optional | SSD1306 OLED, I²C expander, rain sensor, push buttons |

### 2. Install the software

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Under **Preferences → Additional boards manager URLs**, add:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. In **Boards Manager**, install **esp32 by Espressif Systems**. Use version 3.3 or later for a C5 or C6.
4. In **Library Manager**, install these. If it offers to install dependencies, choose **Install All**.

| Library | Author |
|---|---|
| ArduinoJson | Benoit Blanchon (v6 or v7) |
| Adafruit SSD1306 | Adafruit |
| Adafruit GFX Library | Adafruit |
| PubSubClient | Nick O'Leary (or set `USE_MQTT` to 0 in `HydraSprink.ino`) |

### 3. Flash the board

Leave the valves disconnected for now.

1. Download this repository. The folder must be named exactly `HydraSprink`, so if GitHub's download is called something like `HydraSprink-main`, rename it. Keep all the files together.
2. Open `HydraSprink.ino`.
3. Pick your chip under **Tools → Board**, and its port under **Tools → Port**.
4. **C3, C5 and C6 only:** set **Tools → Partition Scheme → Minimal SPIFFS (1.9MB APP with OTA)**. The default is too small for this build on those chips.
5. Click **Upload**.

### 4. Join your Wi-Fi

1. On your phone, connect to the Wi-Fi network **`HydraSprink_AP`**. If the phone warns there is no internet, stay connected.
2. Open `http://192.168.4.1`.
3. Go to **Settings → Wi-Fi and name**, enter your Wi-Fi details, and tap **Save & Reboot**.
4. Rejoin your normal Wi-Fi and open **`http://hydrasprink.local`**. If that doesn't load, use the IP address shown on the OLED, in the Serial Monitor (115200 baud), or in your router's device list.

If you run more than one controller, give each its own device name on the same screen.

### 5. Pick your board

1. Open **Outputs** and choose your **Board layout**. The zones and pins fill in for you.
2. No match? Choose **Blank** and tap free pins to add zones.
3. Tap **Save & Reboot**.
4. Tap **Test** on each zone. The matching relay should click on for about two seconds.
5. If a relay is on when it should be off, flip that zone between **ON = LOW** and **ON = HIGH**.

A classic ESP32 starts on the original wiring (GPIO 16–19, active-low). Every other chip drives nothing until you save a layout.

### 6. First settings

1. **Settings → Timezone:** pick yours. Schedules use it, and it handles daylight saving.
2. **Settings → Weather:** add a free [OpenWeatherMap](https://openweathermap.org) key and your city, for the forecast and rain skip. A new key can take a couple of hours to start working.
3. **Settings → Limits and failsafe:** set how many zones your transformer can power at once.
4. **Zones:** tap a zone's name to rename it.
5. **Schedules:** add your first one.

Then power everything off, [wire up the valves](#wiring), and run each zone for a minute while you watch it.

---

## Set Up the Extras

**Rain skip.** On **Weather**, under **Rain Skip**, choose how far ahead to look and how likely rain has to be. The default is any chance of rain anywhere in the 5-day forecast. That saves the most water, but light rain five days out also stops watering today, so pick a shorter time or a higher chance in hot weather.

**Skip by hand.** On **Zones**, tap **Skip** to skip every schedule for the next 24 hours. **+1 day** adds more, and **Resume** goes back to normal. Zones you start yourself still run.

**Groups.** On **Zones**, tap **New group**, name it, pick its zones and choose **One after another** or **All together**. Groups then appear in the schedule form as well.

**Cycle and soak.** On a zone, tap **Options** and set, for example, 5 minutes of water and 20 of soak. It applies to schedules, groups and Run All, not to runs you start on a single zone.

**Seasonal adjustment.** At the bottom of **Schedules**, set one percentage for the year or one for each month. At 0% schedules pause for that month.

**Master valve or pump.** In **Outputs → Master valve or pump**, choose the output that feeds it and, if needed, its delays. That output stops being a zone and switches on whenever a zone runs.

**Rain sensor and buttons.** [Wire the contact](#rain-sensor-or-button), then in **Outputs → Rain sensor and buttons** tap **Add input** and pick its pin and what it does. Most rain sensors open when wet, which is the default.

**Home Assistant.**

1. In Home Assistant, set up the MQTT integration with a broker, such as the Mosquitto add-on.
2. In HydraSprink, open **Settings → Home Assistant and MQTT**, tick **Connect to an MQTT broker**, and enter the broker's address, user and password.
3. A **HydraSprink** device appears in Home Assistant with a switch for each zone and a button for each group.

A zone switched on from Home Assistant runs until you switch it off or it reaches the longest run.

**PIN.** Set one in **Settings → PIN**. Each phone or computer is asked once.

**Phone app.** On an iPhone, open the page in Safari and tap **Share → Add to Home Screen**. On Android, use **Add to Home screen** in Chrome's menu.

**Backup.** **Settings → Backup and restore** saves everything except passwords, the PIN and the weather key. Do it once setup is finished.

---

## Wiring

> Disconnect power before wiring. These diagrams are for low-voltage irrigation valves (24 VAC). For a mains-powered pump, have the relay switch a pump start relay or contactor rated for the motor, and get an electrician if you're not qualified.

### Relays and valves

Pins shown are the classic ESP32 layout. Yours are listed in the **Outputs** tab.

```
ESP32              Relay module            24 VAC transformer
─────              ────────────            ──────────────────
5V (VIN)   →       VCC
GND        →       GND
GPIO 16    →       IN1
GPIO 17    →       IN2
                   COM1, COM2 ...   ←      one side of the 24 VAC
                   NO1   →  valve 1  →     other side (valve common)
                   NO2   →  valve 2  →     other side (valve common)
```

Use the **NO** (normally open) terminal, so valves stay shut when the controller is off.

### Rain sensor or button

```
GPIO (from the Outputs tab)   ───  contact  ───   GND
```

The pull-up is built in, so no resistor is needed. Connect a **dry contact only**. If a rain sensor is already wired into the valves' 24 V circuit, disconnect it from there first, or it will damage the ESP32.

### I²C expander

```
ESP32              MCP23017 / PCF8574 / TCA9554
─────              ────────────────────────────
3.3V       →       VCC   (and RESET on an MCP23017)
GND        →       GND   (and A0, A1, A2 for address 0x20)
SDA pin    →       SDA
SCL pin    →       SCL
```

SDA and SCL are set in **Outputs → Expanders and I²C**, where **Scan I²C** shows what is answering. Give each expander its own address. If yours has no pull-up resistors, add 4.7 kΩ from SDA and SCL to 3.3V.

### 74HC595

Set its data, clock and latch pins in the same place. Setting the optional **enable** pin as well, with a 10 kΩ resistor from OE to 3.3V, keeps relays off while the board starts.

### OLED

```
ESP32           SSD1306   (pins shown for a classic ESP32)
─────           ───────
3.3V     →      VCC
GND      →      GND
GPIO 21  →      SDA
GPIO 22  →      SCL
```

Turn it on in **Settings → OLED display**, which also shows the pins in use on your board.

---

## Updating

### Over Wi-Fi

1. In the Arduino IDE, choose **Sketch → Export Compiled Binary**.
2. In the `build` folder, find **`HydraSprink.ino.bin`**. Not the ones ending in `bootloader.bin`, `partitions.bin` or `merged.bin`.
3. Upload it in the **Firmware** tab. All zones stop during the update.

### From v0.9.0

- Everything carries over.
- **Schedules now also skip for rain in the forecast**, not only while it rains. Change that on the **Weather** page.

### From v0.7.0

- Wi-Fi, zone names and schedules carry over, and zones stay on GPIO 16–19.
- **Manual ON now stops after 180 minutes.** Change that in **Settings → Limits and failsafe**.
- **Schedules now also skip for rain in the forecast.** Change that on the **Weather** page.
- **If you had edited `ZONE_PINS` or `ACTIVE_LOW` in the sketch, unplug the valve transformer before updating.** Those edits are not saved on the board, so it starts on GPIO 16–19 with ON = LOW. Relays that switch on with HIGH could all come on. Set your pins in the **Outputs** tab, tap **Test** on each zone, then plug the transformer back in.
- Changing the partition scheme needs one flash over USB. Your settings survive.

---

## Troubleshooting

| Problem | Try this |
|---|---|
| `PubSubClient.h: No such file` | Install the PubSubClient library, or set `USE_MQTT` to 0 |
| "Sketch too big" or "exceeds available space" | Set the partition scheme to Minimal SPIFFS ([step 3](#3-flash-the-board)) |
| Serial Monitor is empty on an S3, C3, C5 or C6 | Set **Tools → USB CDC On Boot → Enabled** and flash again |
| `hydrasprink.local` won't load | Use the IP address. Some networks and older Android phones don't support `.local` names |
| The page won't open, but `HydraSprink_AP` is visible | It couldn't reach your Wi-Fi. Join that network and check the details. It also retries by itself every minute |
| Relay is on when the zone is off | Flip **ON = LOW / HIGH** for that zone in **Outputs** |
| "Is not answering" on a zone | The expander isn't responding. Check its power, SDA/SCL and address with **Scan I²C** |
| A pin isn't in the list | It isn't safe to use as an output. The note under the pin map says why |
| A schedule didn't run | Check that it is switched on, the clock in **Settings → Timezone**, whether the **Zones** page says it is skipping, and that this month isn't at 0%. The clock needs internet after a restart |
| A zone says "Waiting its turn" | The zone limit is reached. It starts when another zone finishes |
| Schedules keep skipping for rain | The **Weather** page says why. For forecast rain, shorten the look-ahead or raise the chance. For the rain sensor, check its wiring and contact type |
| Weather shows an error | Check the key and city in **Settings → Weather**. A new key can take a couple of hours to start working |
| OLED stays blank | Try address `0x3D` in **Outputs → Expanders and I²C** |
| Firmware upload fails | Use the plain `HydraSprink.ino.bin`, compiled for this chip |
| Forgot the PIN | Connect USB, open the Serial Monitor at 115200 baud, and send `resetpin` with a line ending |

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
- **Rain skip** — schedules are skipped while it is raining, and when rain or snow is in the forecast within the look-ahead you choose (whole 5-day forecast, 3 days, 2 days, 24 or 12 hours, only while raining, or never) at or above the chance you choose. Runs you start yourself still go ahead. If the weather service can't be reached, a reading older than 2 hours or a forecast older than 6 hours is ignored, so losing internet does not stop watering
- **Skip button** — skips all schedules for 24 hours with one tap, up to 30 days ahead. Survives a power cut
- The main page shows the next watering, or why it will be skipped
- Schedule rows display the current **zone names** (not generic zone numbers); rename a zone and every existing schedule + the Add Schedule dropdown updates within one poll cycle (~3 s)

### Weather
- Current conditions and the 5-day forecast from [OpenWeatherMap](https://openweathermap.org). Both are in its free plan
- Temperature, rain in the last hour, humidity and wind; the next 24 hours in 3-hour steps; and each day's high, low, chance and amount of rain
- Conditions refresh every 10 minutes and the forecast every 30
- Icons are drawn in the page itself, so they need no internet
- A short joke that suits the weather. Tap it for another

### OLED Display
- Optional — select display type in Settings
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
- Mobile-friendly — laid out for phones down to 375px wide; all tabs, inputs, and buttons sized for thumbs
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

---

## Boards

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

## Settings Reference

| Setting | Location | Triggers Reboot? |
|---|---|---|
| Wi-Fi and device name | Settings → Wi-Fi and name | Yes |
| Weather key, city, country, units | Settings → Weather | No |
| Rain skip look-ahead and minimum chance | Weather | No |
| OLED display type | Settings → OLED display | Yes |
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

## MQTT Topics

`<id>` looks like `hydrasprink/hs-a1b2c3` and is shown under **Settings → Home Assistant and MQTT**. Zones and groups count from 1.

| Topic | Payload |
|---|---|
| `<id>/status` | `online` / `offline` |
| `<id>/zone/3/state` | `ON` / `OFF` |
| `<id>/zone/3/set` | `ON`, `OFF`, or minutes |
| `<id>/group/1/set` | `ON`, `OFF`, or minutes for each zone |
| `<id>/stopall/set` | anything |
| `<id>/rain/state` | `ON` while rain, now or in the forecast, is making schedules skip |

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
| `POST /api/weather` | Refresh the weather and forecast now |
| `GET /api/forecast` | The next 24 hours in 3-hour steps, and one entry per day |
| `POST /api/skip` | `{"hours":24}` skips schedules from now, `{"hours":24,"add":true}` adds to the current skip, `{"hours":0}` resumes |

---

## File Structure

```
HydraSprink/
├── HydraSprink.ino   — Firmware (API handlers, scheduling, OLED)
├── boards.h          — Pin table for each chip, and board layouts
├── outputs.h         — Output drivers, layout checks, saving to flash
├── watering.h        — Run queue, groups, limits, master valve, cycle and soak, inputs
├── weather.h         — OpenWeatherMap, forecast, rain skip and manual skip
├── mqttlink.h        — MQTT and Home Assistant
├── auth.h            — PIN
├── html.h            — Web UI. Edit this one
├── html_gz.h         — Compressed copy that is sent to the browser
├── tools/            — pack_html.py makes html_gz.h from html.h
└── docs/             — Screenshots
```

After editing `html.h`, run `python3 tools/pack_html.py`. If you forget, the controller notices and sends your uncompressed page, which just makes the build bigger.

---

## Security, and Why the Browser Says "Not Secure"
The page is served over plain HTTP, and browsers label every HTTP page "not secure". That can't be fixed in firmware: HTTPS needs a certificate that phones trust, and those are only issued for public web addresses, not for `192.168.x.x` or `.local`. A self-signed certificate would swap the label for a full-page warning.

What helps:
- Set a PIN. It isn't encrypted on its way across your network, so don't reuse one
- Add the page to your home screen. On an iPhone it then opens with no address bar
- For a real padlock, put a reverse proxy with your own domain in front of it (Home Assistant, Caddy, Nginx Proxy Manager)

Don't forward a port to it from the internet. Use Home Assistant or a VPN to reach it from outside.

---

## Version History

| Version | Summary |
|---|---|
| **v0.10.0** | Schedules skip for rain or snow in the forecast, with a look-ahead and minimum chance. Skip button for 24 hours at a time, next watering shown on the main page. Weather page with a 5-day forecast, wind, original icons and weather jokes. Clearer weather errors; city names with spaces work |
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
