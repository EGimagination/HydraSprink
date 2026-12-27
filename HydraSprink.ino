/****************************************************
   HYDRASPRINK v0.9.0
   Sprinkler controller for any ESP32 board, up to 32 zones

   Sketch folder must contain:
     HydraSprink.ino   (this file)
     boards.h          (pin tables and board presets)
     outputs.h         (GPIO, I2C expander and 74HC595 drivers)
     watering.h        (run queue, groups, limits, master valve, wired inputs)
     mqttlink.h        (MQTT and Home Assistant)
     auth.h            (PIN)
     html.h            (web UI)
     html_gz.h         (compressed copy of html.h, made by tools/pack_html.py)

   Libraries (install via Library Manager):
     ArduinoJson          - Benoit Blanchon (v6 or v7)
     Adafruit SSD1306     - Adafruit
     Adafruit GFX Library - Adafruit
     PubSubClient         - Nick O'Leary (or set USE_MQTT to 0 below)
****************************************************/

#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <time.h>
#include <Update.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESPmDNS.h>
#include <esp_task_wdt.h>

#define FIRMWARE_VER  "0.9.0"
#define USE_MQTT      1      // 0 = build without the PubSubClient library

// Works with ArduinoJson v6 and v7
#if ARDUINOJSON_VERSION_MAJOR >= 7
  #define JSON_DOC(name, cap) JsonDocument name
  #define ADD_OBJ(arr)        (arr).add<JsonObject>()
#else
  #define JSON_DOC(name, cap) DynamicJsonDocument name(cap)
  #define ADD_OBJ(arr)        (arr).createNestedObject()
#endif

#include "boards.h"
#include "outputs.h"
#include "watering.h"
#include "auth.h"
#include "mqttlink.h"
#include "html.h"
#include "html_gz.h"

#define MAX_SCHEDULES 64
#define RAIN_SKIP_MM  0.0f   // schedules are skipped when last-hour rain > this; 0.0 = skip on ANY reported rain
#define RAIN_STALE_MS 7200000UL  // ignore a rain reading older than 2 hours (weather service unreachable)

// ─────────────────────────────────────────────────
//  OUTPUTS — set up in the web UI (Outputs tab), saved to flash.
//
//  FIRST_BOOT_PRESET is only used when nothing has been saved yet.
//  Put a preset id from boards.h here to ship boards pre-configured.
//  "" = drive no pins until a board is picked in the web UI.
// ─────────────────────────────────────────────────
#if defined(CONFIG_IDF_TARGET_ESP32)
  #define FIRST_BOOT_PRESET "classic-4"   // GPIO 16-19, same as earlier versions
#else
  #define FIRST_BOOT_PRESET ""
#endif

// ─────────────────────────────────────────────────
//  OLED — oledType: 0=None  1=128x32  2=128x64
//  I2C pins and address are set in the Outputs tab.
// ─────────────────────────────────────────────────
Adafruit_SSD1306* oled         = nullptr;
uint8_t           oledType     = 0;
uint8_t           idleScreen   = 0;
unsigned long     lastScreenMs = 0;
#define SCREEN_MS 4000   // rotate idle screens every 4 seconds

// ─────────────────────────────────────────────────
//  GLOBALS
// ─────────────────────────────────────────────────
WebServer    server(80);
Preferences  prefs;

String WIFI_SSID    = "";
String WIFI_PASS    = "";
String OWM_API_KEY  = "";
String OWM_CITY     = "Hollister";
String OWM_COUNTRY  = "US";
bool   USE_IMPERIAL = false;
int    TZ_OFFSET    = -8;    // UTC offset in hours; only used when TZ_RULE is empty
String HOST_NAME    = "hydrasprink";   // http://hydrasprink.local
String TZ_RULE      = "";    // POSIX timezone with DST rules, e.g. PST8PDT,M3.2.0,M11.1.0

// ─────────────────────────────────────────────────
//  SCHEDULES
// ─────────────────────────────────────────────────
#define GROUP_BASE 100       // zone 100 and up means group 0 and up
struct Schedule {
  int  zone        = 0;
  int  hour        = 6;
  int  minute      = 0;
  int  durationSec = 600;
  int  days        = 0x7F;
  bool enabled     = true;
};
Schedule schedules[MAX_SCHEDULES];
int      scheduleCount = 0;
int32_t  lastFiredMin[MAX_SCHEDULES];  // local date+minute each schedule last fired (-1 = never)

// ─────────────────────────────────────────────────
//  WEATHER (always stored in metric)
// ─────────────────────────────────────────────────
struct {
  float  tempC       = 0;
  float  humidity    = 0;
  float  rainMm      = 0;
  String description = "No data";
} weather;

unsigned long lastWeatherMs  = 0;
unsigned long lastWeatherOk  = 0;      // last successful fetch
bool          firstFetchDone = false;
unsigned long bootMs         = 0;
const unsigned long WEATHER_INTERVAL = 600000UL;
unsigned long lastSecondMs = 0;
unsigned long lastRefreshMs = 0;
bool          apFallback   = false;    // Wi-Fi is configured but could not be reached
bool          wifiTrying   = false;
unsigned long lastWifiTry  = 0;
#define WIFI_RETRY_MS 60000UL

// Why schedules are being skipped right now, or "" if they are not
String rainReason() {
  if (rainSensorWet()) return "Rain sensor";
  bool fresh = lastWeatherOk != 0 && millis() - lastWeatherOk < RAIN_STALE_MS;
  return fresh && weather.rainMm > RAIN_SKIP_MM ? "Weather" : "";
}
bool rainActive() { return rainReason().length() > 0; }

// ═════════════════════════════════════════════════
//  SETTINGS PERSISTENCE
// ═════════════════════════════════════════════════
void loadSettings() {
  prefs.begin("hydra", true);
  WIFI_SSID    = prefs.getString("ssid",    "");
  WIFI_PASS    = prefs.getString("pass",    "");
  OWM_API_KEY  = prefs.getString("api",     "");
  OWM_CITY     = prefs.getString("city",    "Hollister");
  OWM_COUNTRY  = prefs.getString("country", "US");
  USE_IMPERIAL = prefs.getBool("imperial",  false);
  oledType     = (uint8_t)prefs.getInt("oled", 0);
  TZ_OFFSET    = prefs.getInt("tzOffset", -8);
  TZ_RULE      = prefs.getString("tzRule",  "");
  HOST_NAME    = prefs.getString("hostName", "hydrasprink");
  prefs.end();
}
void saveSettings() {
  prefs.begin("hydra", false);
  prefs.putString("ssid",    WIFI_SSID);
  prefs.putString("pass",    WIFI_PASS);
  prefs.putString("api",     OWM_API_KEY);
  prefs.putString("city",    OWM_CITY);
  prefs.putString("country", OWM_COUNTRY);
  prefs.putBool("imperial",  USE_IMPERIAL);
  prefs.putInt("oled",       (int)oledType);
  prefs.putInt("tzOffset",   TZ_OFFSET);
  prefs.putString("tzRule",  TZ_RULE);
  prefs.putString("hostName", HOST_NAME);
  prefs.end();
}
void loadZoneNames() {
  prefs.begin("zones", true);
  for (int i = 0; i < hw.count; i++)
    zones[i].name = prefs.getString(("z"+String(i)).c_str(), "Zone "+String(i+1));
  prefs.end();
}
void saveZoneName(int i) {
  prefs.begin("zones", false);
  prefs.putString(("z"+String(i)).c_str(), zones[i].name);
  prefs.end();
  cfgRev++;
}
void loadSchedules() {
  prefs.begin("sched", true);
  scheduleCount = prefs.getInt("cnt", 0);
  if (scheduleCount < 0 || scheduleCount > MAX_SCHEDULES) scheduleCount = 0;
  for (int i = 0; i < scheduleCount; i++)
    prefs.getBytes(("s"+String(i)).c_str(), &schedules[i], sizeof(Schedule));
  prefs.end();
}
void saveSchedules() {
  prefs.begin("sched", false);
  prefs.putInt("cnt", scheduleCount);
  for (int i = 0; i < scheduleCount; i++)
    prefs.putBytes(("s"+String(i)).c_str(), &schedules[i], sizeof(Schedule));
  prefs.end();
}

// Decides which outputs to drive. Nothing is energised if the layout is unsafe.
void loadOutputs() {
  if (!hwLoad()) {
    const Preset* p = findPreset(FIRST_BOOT_PRESET);
    if (p) hwFromPreset(hw, *p);
    else { hwFromPreset(hw, *findPreset("blank")); hw.preset[0] = 0; }
  }
  String err;
  if (!hwValidate(hw, oledType != 0, err)) {
    Serial.println("[Out] Layout rejected: " + err);
    hwProblem = err;
    hw.count  = 0;
    if (!pinAllowed(hw.sda, hw.preset, true) || !pinAllowed(hw.scl, hw.preset, true)) hw.sda = hw.scl = -1;
  }
  outputsBegin();
  inputsBegin();
  Serial.printf("[Out] %s, %d output(s)\n", CHIP_NAME, hw.count);
}

// ═════════════════════════════════════════════════
//  OLED INIT
// ═════════════════════════════════════════════════
void initOLED() {
  if (oledType == 0) {
    if (oled) { delete oled; oled = nullptr; }
    return;
  }
  i2cBegin();
  if (!i2cUp) { Serial.println("[OLED] No I2C pins set"); return; }
  int h = (oledType == 2) ? 64 : 32;
  if (oled) delete oled;
  oled = new Adafruit_SSD1306(128, h, &Wire, -1);
  if (!oled->begin(SSD1306_SWITCHCAPVCC, hw.oledAddr, true, false)) {
    Serial.println("[OLED] Init failed — check wiring/address");
    delete oled; oled = nullptr; return;
  }
  oled->clearDisplay();
  oled->setTextColor(SSD1306_WHITE);
  oled->setTextSize(1);
  oled->setCursor(0, 0);
  oled->println("  HydraSprink");
  if (oledType == 2) {
    oled->println(); oled->println("  v" FIRMWARE_VER);
    oled->println(); oled->println("  Starting...");
  } else {
    oled->println("  v" FIRMWARE_VER " Starting");
  }
  oled->display();
  Serial.printf("[OLED] Init OK (%dx%d at 0x%02X)\n", 128, h, hw.oledAddr);
}

// ═════════════════════════════════════════════════
//  OLED DRAW HELPERS
// ═════════════════════════════════════════════════
String fmtSec(int sec) {
  if (sec <= 0) return "--";
  if (sec >= 60) return String(sec/60) + "m " + String(sec%60) + "s";
  return String(sec) + "s";
}
int getActiveZones(int* out) {
  int n = 0;
  for (int i = 0; i < hw.count; i++) if (zones[i].active) out[n++] = i;
  return n;
}
int getUsedZones(int* out) {
  int n = 0;
  for (int i = 0; i < hw.count; i++) if (isZone(i)) out[n++] = i;
  return n;
}

// ── 128x32 ─────────────────────────────────────
void draw32_zones() {
  int active[MAX_OUTPUTS], used[MAX_OUTPUTS];
  int n = getActiveZones(active), total = getUsedZones(used);
  oled->setTextSize(1);
  oled->setCursor(0, 0);
  if (total <= 4) {
    for (int i = 0; i < total; i++) {
      oled->print("Z"); oled->print(used[i]+1);
      oled->print(zones[used[i]].active ? "+" : "-"); oled->print(" ");
    }
  } else {
    oled->print(total); oled->print(" zones, "); oled->print(n); oled->print(" on");
  }
  oled->setCursor(0, 12);
  if (n == 0) {
    oled->print("All zones idle");
  } else {
    int z = active[idleScreen % n];   // several running: take turns
    String nm = zones[z].name; if (nm.length() > 7) nm = nm.substring(0,7);
    oled->print(nm); oled->print(": ");
    oled->print(zones[z].manualOn ? "Manual" : fmtSec(zones[z].timerRemaining));
    if (n > 1) { oled->print(" +"); oled->print(n-1); }
  }
  oled->setCursor(0, 24);
  oled->print(rainActive() ? "! Rain skip ON" : "  Rain skip off");
}
void draw32_weather() {
  oled->setTextSize(1); oled->setCursor(0, 0);
  if (USE_IMPERIAL) { oled->print(weather.tempC*9/5+32, 1); oled->print("F  "); }
  else              { oled->print(weather.tempC, 1);        oled->print("C  "); }
  oled->print((int)weather.humidity); oled->print("% RH");
  oled->setCursor(0, 12);
  String d = weather.description; if (d.length() > 21) d = d.substring(0,21); oled->print(d);
  oled->setCursor(0, 24); oled->print("Rain: ");
  if (USE_IMPERIAL) { oled->print(weather.rainMm/25.4, 2); oled->print("in"); }
  else              { oled->print(weather.rainMm, 1);       oled->print("mm"); }
}
void draw32_network() {
  oled->setTextSize(1);
  oled->setCursor(0, 0); oled->print("HydraSprink");
  oled->setCursor(0, 12);
  oled->print(WiFi.status()==WL_CONNECTED ? WiFi.localIP().toString() : "AP: HydraSprink_AP");
  oled->setCursor(0, 24);
  struct tm ti;
  if (getLocalTime(&ti, 0)) { char buf[16]; strftime(buf,sizeof(buf),"%a %H:%M:%S",&ti); oled->print(buf); }
  else oled->print("Time: syncing...");
}

// ── 128x64 ─────────────────────────────────────
void draw64_zones() {
  // Four rows fit. Running zones are listed first, more are shown page by page.
  int list[MAX_OUTPUTS];
  int n = getActiveZones(list);
  int turn = idleScreen;
  if (n == 0) { n = getUsedZones(list); turn = idleScreen / 4; }
  int pages = max(1, (n + 3) / 4), page = turn % pages;
  oled->setTextSize(1); oled->setCursor(0, 0);
  if (n == 0) { oled->print("-- ZONE STATUS --"); oled->setCursor(0, 24); oled->print("No outputs set up"); return; }
  if (pages > 1) oled->printf("-- ZONES %d/%d --", page+1, pages);
  else           oled->print("-- ZONE STATUS --");
  for (int row = 0; row < 4 && page*4 + row < n; row++) {
    int i = list[page*4 + row];
    oled->setCursor(0, 10 + row*12);
    oled->print(zones[i].active ? "[*] " : "[ ] ");
    String nm = zones[i].name; if (nm.length() > 8) nm = nm.substring(0,8); oled->print(nm);
    String st = zones[i].active
      ? (zones[i].manualOn ? "ON" : fmtSec(zones[i].timerRemaining)) : "OFF";
    oled->setCursor(128 - (int)st.length()*6, 10 + row*12); oled->print(st);
  }
  oled->setCursor(0, 56);
  oled->print(rainActive() ? "! Rain skip active" : "Rain skip: off");
}
void draw64_weather() {
  oled->setTextSize(1); oled->setCursor(0, 0); oled->print("-- WEATHER --");
  oled->setTextSize(2); oled->setCursor(0, 12);
  if (USE_IMPERIAL) { oled->print(weather.tempC*9/5+32, 1); oled->print("F"); }
  else              { oled->print(weather.tempC, 1);        oled->print("C"); }
  oled->setTextSize(1);
  oled->setCursor(0, 32);
  String d = weather.description; if (d.length() > 21) d = d.substring(0,21); oled->print(d);
  oled->setCursor(0, 44); oled->print("Humidity: "); oled->print((int)weather.humidity); oled->print("%");
  oled->setCursor(0, 56); oled->print("Rain: ");
  if (USE_IMPERIAL) { oled->print(weather.rainMm/25.4, 2); oled->print("in"); }
  else              { oled->print(weather.rainMm, 1);       oled->print("mm"); }
}
void draw64_time() {
  struct tm ti;
  oled->setTextSize(1); oled->setCursor(0, 0); oled->print("-- TIME & NET --");
  if (getLocalTime(&ti, 0)) {
    char hhmm[6]; strftime(hhmm, sizeof(hhmm), "%H:%M", &ti);
    oled->setTextSize(2); oled->setCursor(20, 14); oled->print(hhmm);
    char ss[4]; strftime(ss, sizeof(ss), ":%S", &ti);
    oled->setTextSize(1); oled->setCursor(96, 22); oled->print(ss);
    char date[20]; strftime(date, sizeof(date), "%a %d %b %Y", &ti);
    oled->setCursor(0, 40); oled->print(date);
  } else {
    oled->setTextSize(1); oled->setCursor(0, 20); oled->print("Syncing NTP...");
  }
  oled->setTextSize(1); oled->setCursor(0, 56);
  oled->print(WiFi.status()==WL_CONNECTED ? WiFi.localIP().toString() : "AP: HydraSprink_AP");
}
void draw64_schedules() {
  oled->setTextSize(1); oled->setCursor(0, 0); oled->print("-- SCHEDULES --");
  if (scheduleCount == 0) { oled->setCursor(0, 24); oled->print("No schedules set"); return; }
  int shown = min(scheduleCount, 4);
  for (int i = 0; i < shown; i++) {
    Schedule& s = schedules[i]; oled->setCursor(0, 12 + i*12);
    char buf[22];
    snprintf(buf, sizeof(buf), s.zone < GROUP_BASE ? "Z%d %02d:%02d %dm %s" : "G%d %02d:%02d %dm %s",
             s.zone % GROUP_BASE + 1, s.hour, s.minute, s.durationSec/60, s.enabled ? "ON" : "OFF");
    oled->print(buf);
  }
  if (scheduleCount > 4) {
    oled->setCursor(0, 56); oled->print("+"); oled->print(scheduleCount-4); oled->print(" more");
  }
}

// ── Main update — called every SCREEN_MS ────────
void updateOLED() {
  if (!oled) return;
  int active[MAX_OUTPUTS];
  bool anyActive = getActiveZones(active) > 0;
  oled->clearDisplay();
  if (anyActive) {
    if (oledType == 1) draw32_zones();
    else               draw64_zones();
  } else {
    if (oledType == 1) {
      switch (idleScreen % 3) {
        case 0: draw32_zones();   break;
        case 1: draw32_weather(); break;
        case 2: draw32_network(); break;
      }
    } else {
      switch (idleScreen % 4) {
        case 0: draw64_zones();     break;
        case 1: draw64_weather();   break;
        case 2: draw64_time();      break;
        case 3: draw64_schedules(); break;
      }
    }
  }
  oled->display();
}

// ═════════════════════════════════════════════════
//  WIFI
// ═════════════════════════════════════════════════
void applyTimezone() {
  char tz[16];
  if (TZ_OFFSET <= 0) snprintf(tz, sizeof(tz), "UTC%d", -TZ_OFFSET);
  else                snprintf(tz, sizeof(tz), "UTC-%d", TZ_OFFSET);
  setenv("TZ", TZ_RULE.length() ? TZ_RULE.c_str() : tz, 1);
  tzset();
  Serial.printf("[Time] TZ set to %s\n", getenv("TZ"));
}
void startName() {           // http://<name>.local, so the address survives a new IP
  if (MDNS.begin(HOST_NAME.c_str())) MDNS.addService("http", "tcp", 80);
}
void startClock() {
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  applyTimezone();          // configTime() resets TZ, so this goes second
}

// After a power cut the controller boots faster than most routers. Keep trying
// instead of sitting in AP mode with no clock, which would stop every schedule.
void retryWiFi(unsigned long now) {
  if (!apFallback) return;
  if (WiFi.status() == WL_CONNECTED) {
    apFallback = false;
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_STA);
    Serial.println("[WiFi] Reconnected: " + WiFi.localIP().toString());
    startClock();
    startName();
    firstFetchDone = false; bootMs = now;   // fetch weather again
    return;
  }
  if (wifiTrying && now - lastWifiTry > 15000UL) { wifiTrying = false; WiFi.mode(WIFI_AP); }
  if (now - lastWifiTry < WIFI_RETRY_MS) return;
  lastWifiTry = now;
  if (WiFi.softAPgetStationNum() > 0) return;   // someone is using the setup page
  Serial.println("[WiFi] Retrying " + WIFI_SSID);
  wifiTrying = true;
  WiFi.mode(WIFI_AP_STA);
  WiFi.begin(WIFI_SSID.c_str(), WIFI_PASS.c_str());
}

void connectWiFi() {
  if (WIFI_SSID == "") {
    Serial.println("[WiFi] No SSID — AP: HydraSprink_AP");
    WiFi.mode(WIFI_AP);
    WiFi.softAP("HydraSprink_AP");
    Serial.println("[AP] " + WiFi.softAPIP().toString());
    return;
  }
  WiFi.setHostname(HOST_NAME.c_str());
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID.c_str(), WIFI_PASS.c_str());
  Serial.print("[WiFi] Connecting");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(500); Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WiFi] " + WiFi.localIP().toString());
    startName();
  } else {
    Serial.println("\n[WiFi] Failed — AP: HydraSprink_AP");
    WiFi.mode(WIFI_AP);
    WiFi.softAP("HydraSprink_AP");
    Serial.println("[AP] " + WiFi.softAPIP().toString());
    apFallback = true; lastWifiTry = millis();
  }
}

// ═════════════════════════════════════════════════
//  WEATHER
// ═════════════════════════════════════════════════
void fetchWeather() {
  if (WiFi.status() != WL_CONNECTED || OWM_API_KEY == "") return;
  String url = "http://api.openweathermap.org/data/2.5/weather?q="
               + OWM_CITY + "," + OWM_COUNTRY
               + "&appid=" + OWM_API_KEY + "&units=metric";
  // Passing our own plain client keeps the unused HTTPS stack out of the build
  WiFiClient client;
  HTTPClient http;
  http.begin(client, url); http.setTimeout(5000);
  int code = http.GET();
  if (code == 200) {
    JSON_DOC(doc, 2048);
    deserializeJson(doc, http.getStream());
    weather.tempC       = doc["main"]["temp"]    | 0.0f;
    weather.humidity    = doc["main"]["humidity"] | 0.0f;
    weather.rainMm      = doc["rain"]["1h"]        | 0.0f;
    weather.description = doc["weather"][0]["description"].as<String>();
    lastWeatherOk = millis();
    Serial.printf("[Weather] %.1fC  Hum:%.0f%%  Rain:%.1fmm\n",
                  weather.tempC, weather.humidity, weather.rainMm);
  } else {
    Serial.printf("[Weather] HTTP error %d\n", code);
    weather.description = "Error " + String(code);
  }
  http.end();
}

// ═════════════════════════════════════════════════
//  1-SECOND UPDATES
// ═════════════════════════════════════════════════
void updateSchedules() {
  struct tm ti;
  if (!getLocalTime(&ti, 0)) return;   // don't wait: the default blocks for 5 s
  int h = ti.tm_hour, m = ti.tm_min, todayBit = 1 << ti.tm_wday;
  // Local date + minute. Including the date matters: with minute-of-week alone, a
  // schedule set for one day a week matched its own key a week later and never ran again.
  int32_t minuteKey = (ti.tm_year * 366 + ti.tm_yday) * 1440 + h * 60 + m;
  for (int i = 0; i < scheduleCount; i++) {
    Schedule& s = schedules[i];
    if (!s.enabled || !(s.days & todayBit)) continue;
    // Fire within the same minute window; lastFiredMin prevents double-fire
    if (s.hour == h && s.minute == m && lastFiredMin[i] != minuteKey) {
      lastFiredMin[i] = minuteKey;
      const char* kind = s.zone < GROUP_BASE ? "Zone" : "Group";
      int num = s.zone % GROUP_BASE, pct = opts.season[ti.tm_mon];
      if (rainActive()) {
        Serial.printf("[Sched] %s %d SKIPPED: rain (%s)\n", kind, num+1, rainReason().c_str());
        continue;
      }
      if (pct == 0) { Serial.printf("[Sched] %s %d SKIPPED: 0%% this month\n", kind, num+1); continue; }
      int32_t sec = max(1L, (long)s.durationSec * pct / 100);
      int n = s.zone < GROUP_BASE ? runSet(1UL << num, sec, true, SRC_SCHED)
            : isGroup(num)        ? runSet(groups[num].mask, sec, groups[num].together, SRC_SCHED) : 0;
      Serial.printf("[Sched] %s %d -> %lds (local %02d:%02d, %d%%)%s\n", kind, num+1, (long)sec, h, m, pct,
                    n ? "" : " FAILED: no such output");
    }
  }
}

// ═════════════════════════════════════════════════
//  HTTP HANDLERS
// ═════════════════════════════════════════════════
// The page is sent compressed. If html.h was edited since html_gz.h was made, the
// checksums differ and the plain page is sent instead, so edits always show up.
#if __cplusplus >= 201402L
constexpr uint32_t pageHash(const char* p, size_t n) {
  uint32_t h = 2166136261u;
  for (size_t i = 0; i < n; i++) h = (h ^ (uint8_t)p[i]) * 16777619u;
  return h;
}
constexpr bool PAGE_PACKED = sizeof(INDEX_HTML) - 1 == HTML_SRC_LEN && pageHash(INDEX_HTML, sizeof(INDEX_HTML) - 1) == HTML_SRC_HASH;
#else
constexpr bool PAGE_PACKED = false;
#endif
void handleRoot() {
  if (PAGE_PACKED) {
    server.sendHeader("Content-Encoding", "gzip");
    server.send_P(200, "text/html", (const char*)INDEX_GZ, sizeof(INDEX_GZ));
  } else server.send_P(200, "text/html", INDEX_HTML);
}
void handleIcon() {
  server.sendHeader("Cache-Control", "max-age=604800");
  server.send_P(200, "image/png", (const char*)ICON_PNG, sizeof(ICON_PNG));
}
void handleManifest() {
  server.send(200, "application/manifest+json",
    "{\"name\":\"HydraSprink\",\"short_name\":\"HydraSprink\",\"start_url\":\"/\",\"display\":\"standalone\","
    "\"background_color\":\"#0a0f1a\",\"theme_color\":\"#0a0f1a\",\"icons\":[{\"src\":\"/icon.png\",\"sizes\":\"180x180\",\"type\":\"image/png\"}]}");
}
void sendOk()                          { server.send(200, "application/json", "{\"ok\":true}"); }
void sendErr(int code, const String& m){ server.send(code, "text/plain", m); }
void restartSoon()                     { delay(300); ESP.restart(); }

// Reads the JSON body into `doc`, or answers with an error
#define READ_BODY(cap) \
  JSON_DOC(doc, cap); \
  if (!server.hasArg("plain") || deserializeJson(doc, server.arg("plain"))) { sendErr(400, "Bad JSON"); return; }
#define SEND_DOC() { String out; serializeJson(doc, out); server.send(200, "application/json", out); }

// ── PIN ────────────────────────────────────────
typedef void (*Handler)();
std::function<void()> locked(Handler h) {     // wraps a handler so it needs the PIN
  return [h]() { if (signedIn(server)) h(); else sendErr(401, "PIN needed"); };
}
void handleLogin() {
  READ_BODY(256);
  if (pinLocked()) { sendErr(429, "Too many tries. Wait a minute."); return; }
  if (pinSet() && !pinMatches(String(doc["pin"] | ""))) { sendErr(403, "Wrong PIN"); return; }
  sendPinCookie(server);
  sendOk();
}
void handlePinPost() {        // {"pin":"new or empty to remove","old":"current"}
  READ_BODY(256);
  String pin = doc["pin"] | "";
  if (pin.length() && (pin.length() < 4 || pin.length() > 32)) { sendErr(400, "Use 4 to 32 characters"); return; }
  if (pinLocked()) { sendErr(429, "Too many tries. Wait a minute."); return; }
  if (pinSet() && !pinMatches(String(doc["old"] | ""))) { sendErr(403, "Current PIN is wrong"); return; }
  savePin(pin);
  sendPinCookie(server);      // keep this device signed in
  sendOk();
}

// ── Schedules and groups as JSON ───────────────
void putSchedule(JsonObject o, const Schedule& s) {
  if (s.zone < GROUP_BASE) o["zone"] = s.zone; else o["group"] = s.zone - GROUP_BASE;
  o["hour"] = s.hour; o["minute"] = s.minute; o["durationSec"] = s.durationSec;
  o["days"] = s.days; o["enabled"] = s.enabled;
}
// Fields that are missing keep the value already in `s`, so a partial edit works
bool readSchedule(JsonObject o, Schedule& s, String& err) {
  if (!o["group"].isNull())     s.zone = GROUP_BASE + constrain(o["group"].as<int>(), 0, 99);
  else if (!o["zone"].isNull()) s.zone = o["zone"].as<int>();
  s.hour = o["hour"] | s.hour; s.minute = o["minute"] | s.minute; s.durationSec = o["durationSec"] | s.durationSec;
  s.days = o["days"] | s.days; s.enabled = o["enabled"] | s.enabled;
  if (s.zone < 0 || (s.zone >= MAX_OUTPUTS && s.zone < GROUP_BASE) || s.zone >= GROUP_BASE + MAX_GROUPS) { err = "Bad zone";         return false; }
  if (s.hour < 0 || s.hour > 23 || s.minute < 0 || s.minute > 59)                                        { err = "Bad start time";   return false; }
  if (s.durationSec < 1 || s.durationSec > 86400)                                                        { err = "Bad duration";     return false; }
  if (!(s.days & 0x7F))                                                                                  { err = "Pick at least one day"; return false; }
  return true;
}
void putGroup(JsonObject o, const Group& g) {
  o["used"] = g.used != 0;
  if (!g.used) return;
  o["name"] = String(g.name); o["together"] = g.together != 0; o["minutes"] = g.minutes; o["mask"] = g.mask;
}
bool readGroup(JsonObject o, Group& g, String& err) {
  String n = o["name"] | (const char*)g.name;
  uint32_t mask = o["mask"] | g.mask;
  if (!n.length()) { err = "Give the group a name";        return false; }
  if (!mask)       { err = "Pick at least one zone";       return false; }
  strlcpy(g.name, n.c_str(), sizeof(g.name));
  g.mask = mask; g.used = 1;
  g.together = o["together"] | (g.together != 0);
  g.minutes  = constrain(o["minutes"] | (g.minutes ? (int)g.minutes : 10), 1, 180);
  return true;
}

void handleStatus() {
  JSON_DOC(doc, 20480);
  doc["version"]  = FIRMWARE_VER;
  doc["imperial"] = USE_IMPERIAL;
  doc["oled"]     = (int)oledType;
  doc["tzOffset"]  = TZ_OFFSET;
  doc["ip"]       = WiFi.isConnected() ? WiFi.localIP().toString() : WiFi.softAPIP().toString();
  doc["chip"]     = CHIP_NAME;
  doc["problem"]  = hwProblem;
  doc["rainSkip"] = rainActive();
  doc["rainWhy"]  = rainReason();
  doc["rev"]      = cfgRev;             // changes when /api/options is worth reading again
  doc["mqtt"]     = mqttState();
  doc["queued"]   = jobCount;
  if (outUsed(hw.master)) doc["master"] = masterOn;
  JsonArray qa = doc["queue"].to<JsonArray>();
  for (int i = 0; i < jobCount && i < 16; i++) {
    JsonObject q = ADD_OBJ(qa);
    q["zone"] = jobs[i].zone; q["sec"] = jobs[i].sec;
    q["soak"] = jobs[i].notBefore > upSec ? jobs[i].notBefore - upSec : 0;
  }
  struct tm ti;
  if (getLocalTime(&ti, 0)) {
    char t[24]; strftime(t, sizeof(t), "%a %H:%M", &ti);
    doc["time"] = String(t);
  }

  JsonArray za = doc["zones"].to<JsonArray>();
  for (int i = 0; i < hw.count; i++) {
    JsonObject z = ADD_OBJ(za);
    z["used"]           = isZone(i);
    z["out"]            = outputLabel(hw.out[i]);
    z["online"]         = outputOnline(i);
    z["active"]         = zones[i].active;
    z["manualOn"]       = zones[i].manualOn;
    z["timerRemaining"] = zones[i].timerRemaining;
    z["waiting"]        = !zones[i].active && isWaiting(i);
    z["name"]           = zones[i].name;
  }
  JsonObject w = doc["weather"].to<JsonObject>();
  w["tempC"] = weather.tempC; w["humidity"] = weather.humidity;
  w["rainMm"] = weather.rainMm; w["description"] = weather.description;

  JsonArray sa = doc["schedules"].to<JsonArray>();
  for (int i = 0; i < scheduleCount; i++) putSchedule(ADD_OBJ(sa), schedules[i]);
  String out; serializeJson(doc, out);
  server.send(200, "application/json", out);
}

void handleSettingsGet() {
  JSON_DOC(doc, 1536);
  doc["ssid"]=WIFI_SSID; doc["api"]=OWM_API_KEY;
  doc["city"]=OWM_CITY; doc["country"]=OWM_COUNTRY;
  doc["imperial"]=USE_IMPERIAL; doc["oled"]=(int)oledType; doc["tzOffset"]=TZ_OFFSET;
  doc["hostName"]=HOST_NAME; doc["pinSet"]=pinSet();
  JsonObject m = doc["mqtt"].to<JsonObject>();
  m["on"]=mqttCfg.on; m["ha"]=mqttCfg.ha; m["host"]=mqttCfg.host; m["port"]=mqttCfg.port; m["user"]=mqttCfg.user;
  m["hasPass"]=mqttCfg.pass.length()>0; m["id"]="hydrasprink/"+deviceId();
  doc["tzRule"]=TZ_RULE; doc["sda"]=hw.sda; doc["scl"]=hw.scl; doc["oledAddr"]=hw.oledAddr;
  String out; serializeJson(doc, out);
  server.send(200, "application/json", out);
}

void handleSettingsPost() {
  READ_BODY(1536);

  // Turning the OLED on claims two pins, so check them before changing anything
  if (!doc["oled"].isNull() && doc["oled"].as<int>() != 0) {
    String err;
    if (!hwValidate(hw, true, err)) { server.send(400, "text/plain", err); return; }
  }

  bool needRestart = false, newWeather = false;
  if (!doc["ssid"].isNull() && doc["ssid"].as<String>() != WIFI_SSID)
    { WIFI_SSID=doc["ssid"].as<String>(); needRestart=true; }
  if (!doc["pass"].isNull() && doc["pass"].as<String>() != "")
    { WIFI_PASS=doc["pass"].as<String>(); needRestart=true; }
  if (!doc["api"].isNull() && doc["api"].as<String>() != OWM_API_KEY)
    { OWM_API_KEY=doc["api"].as<String>(); newWeather=true; }
  if (!doc["city"].isNull() && doc["city"].as<String>() != OWM_CITY)
    { OWM_CITY=doc["city"].as<String>(); newWeather=true; }
  if (!doc["country"].isNull() && doc["country"].as<String>() != OWM_COUNTRY)
    { OWM_COUNTRY=doc["country"].as<String>(); newWeather=true; }
  if (!doc["hostName"].isNull() && doc["hostName"].as<String>() != HOST_NAME) {
    String n = doc["hostName"].as<String>();
    bool ok = n.length() > 0 && n.length() <= 24;
    for (size_t i = 0; i < n.length(); i++) ok &= isalnum((unsigned char)n[i]) || (n[i] == '-' && i > 0);
    if (!ok) { sendErr(400, "Device name: letters, numbers and dashes only"); return; }
    HOST_NAME = n; needRestart = true;
  }
  if (!doc["mqtt"].isNull()) {           // live, no reboot needed
    JsonObject m = doc["mqtt"];
    mqttRestart();
    mqttCfg.on   = m["on"]   | mqttCfg.on;
    mqttCfg.ha   = m["ha"]   | mqttCfg.ha;
    mqttCfg.host = m["host"] | mqttCfg.host.c_str();
    mqttCfg.port = constrain(m["port"] | (int)mqttCfg.port, 1, 65535);
    mqttCfg.user = m["user"] | mqttCfg.user.c_str();
    if (String(m["pass"] | "").length()) mqttCfg.pass = m["pass"].as<String>();
    if (!mqttCfg.user.length()) mqttCfg.pass = "";
    saveMqtt();
  }
  if (!doc["imperial"].isNull())
    USE_IMPERIAL = doc["imperial"].as<bool>();
  if (!doc["oled"].isNull()) {
    uint8_t nv = (uint8_t)doc["oled"].as<int>();
    if (nv != oledType) { oledType=nv; needRestart=true; }
  }
  if (!doc["tzOffset"].isNull() || !doc["tzRule"].isNull()) {
    if (!doc["tzOffset"].isNull()) TZ_OFFSET = constrain(doc["tzOffset"].as<int>(), -12, 14);
    if (!doc["tzRule"].isNull()) {
      String r = doc["tzRule"].as<String>();
      if (r.length() < 48) TZ_RULE = r;
    }
    applyTimezone();   // live, no reboot needed
  }
  if (newWeather) { firstFetchDone = false; bootMs = millis() - 2500; }   // fetch in half a second
  saveSettings();
  server.send(200, "text/plain", needRestart ? "restart" : "ok");
  if (needRestart) { Serial.println("[Settings] Rebooting..."); delay(300); ESP.restart(); }
}

void sendRun(int z, RunResult r) {
  if      (r == RUN_FAILED)  sendErr(503, outputLabel(hw.out[z]) + " is not answering");
  else if (r == RUN_WAITING) server.send(200, "application/json", "{\"ok\":true,\"waiting\":true}");
  else                       sendOk();
}
void handleZonePost() {
  READ_BODY(256);
  int    zone    = doc["zone"]   | -1;
  int    group   = doc["group"]  | -1;
  String action  = doc["action"] | "";
  int    minutes = constrain(doc["minutes"] | 0, 0, 1440);

  if (action == "stopall")   { stopAll();  sendOk(); return; }
  if (action == "skip")      { skipNext(); sendOk(); return; }
  if (action == "groupstop") { stopGroup(group); sendOk(); return; }
  if (action == "sequence" || action == "group") {
    int n;
    if (action == "sequence") { stopAll(); n = runSet(allZones(), (minutes ? minutes : 5) * 60L, false, SRC_GROUP); }
    else                      n = runGroup(group, minutes);
    if (!n)                              { sendErr(400, "No zones to run"); return; }
    if (!activeCount() && !jobCount)     { sendErr(503, "No output could be switched on"); return; }
    sendOk(); return;
  }
  if (action == "test") {                                  // short click to find the relay
    if (!outUsed(zone))                          { sendErr(400, "Bad zone"); return; }
    if (zones[zone].active || (zone == hw.master && masterOn)) { sendErr(409, "Zone is already on"); return; }
    if (zone == hw.master) { masterTestTo = upSec + 2; updateMaster(); sendOk(); return; }
    sendRun(zone, beginZone(zone, 2, false, SRC_USER, 0, 0) ? RUN_STARTED : RUN_FAILED);
    return;
  }
  if (action == "rename" && outUsed(zone)) {
    String fb = "Zone "+String(zone+1);
    zones[zone].name = String(doc["name"] | fb.c_str()).substring(0, 32);
    saveZoneName(zone);
    sendOk(); return;
  }
  if (!isZone(zone)) { sendErr(400, "Bad zone"); return; }
  if      (action == "manual") sendRun(zone, runZone(zone, 0));
  else if (action == "timer")  sendRun(zone, runZone(zone, (minutes ? minutes : 5) * 60L));
  else if (action == "stop")   { stopZone(zone); sendOk(); }
  else                         sendErr(400, "Bad action");
}

// POST /api/schedule        add, or edit when "id" is given
void handleSchedulePost() {
  READ_BODY(512);
  int id = doc["id"] | -1;
  bool edit = !doc["id"].isNull();
  if (edit ? (id < 0 || id >= scheduleCount) : scheduleCount >= MAX_SCHEDULES) { sendErr(400, edit ? "Bad schedule" : "That's the limit of " + String(MAX_SCHEDULES) + " schedules"); return; }
  Schedule s;
  if (edit) s = schedules[id];
  String err;
  if (!readSchedule(doc.as<JsonObject>(), s, err)) { sendErr(400, err); return; }
  if (s.zone < GROUP_BASE ? !isZone(s.zone) && !(edit && s.zone == schedules[id].zone) : !isGroup(s.zone - GROUP_BASE)) { sendErr(400, "That zone or group is not in use"); return; }
  if (!edit) id = scheduleCount++;
  // Same start time: keep the marker, so an edit within that minute can't run it twice
  if (!edit || s.hour != schedules[id].hour || s.minute != schedules[id].minute) lastFiredMin[id] = -1;
  schedules[id] = s;
  saveSchedules();
  sendOk();
}

void doScheduleDelete(int idx) {
  if (idx<0||idx>=scheduleCount) { server.send(400,"text/plain","Bad index"); return; }
  for (int i=idx; i<scheduleCount-1; i++) { schedules[i]=schedules[i+1]; lastFiredMin[i]=lastFiredMin[i+1]; }
  scheduleCount--;
  saveSchedules();
  sendOk();
}

// ═════════════════════════════════════════════════
//  GROUPS AND WATERING OPTIONS
// ═════════════════════════════════════════════════
void handleGroupPost() {      // add, or edit when "id" is given
  READ_BODY(512);
  int id = doc["id"] | -1;
  if (doc["id"].isNull()) for (id = 0; id < MAX_GROUPS && groups[id].used; id++);
  else if (!isGroup(id)) { sendErr(400, "Bad group"); return; }
  if (id >= MAX_GROUPS)  { sendErr(400, "That's the limit of " + String(MAX_GROUPS) + " groups"); return; }
  Group g = groups[id];
  String err;
  if (!readGroup(doc.as<JsonObject>(), g, err)) { sendErr(400, err); return; }
  groups[id] = g;
  saveGroups();
  sendOk();
}
void doGroupDelete(int id) {
  if (!isGroup(id)) { sendErr(400, "Bad group"); return; }
  int n = 0;
  for (int i = 0; i < scheduleCount; i++) n += schedules[i].zone == GROUP_BASE + id;
  if (n) { sendErr(409, "Used by " + String(n) + (n == 1 ? " schedule" : " schedules") + ". Change or delete that first."); return; }
  for (int i = 0; i < MAX_INPUTS; i++)
    if (hw.in[i].action == IN_GROUP && hw.in[i].arg == id) { sendErr(409, "Used by input " + String(i+1) + ". Change that first."); return; }
  memset(&groups[id], 0, sizeof(Group));
  saveGroups();
  sendOk();
}

void putOptions(JsonObject o) {
  o["maxOn"] = opts.maxOn; o["maxRun"] = opts.maxRun;
  o["masterOn"] = opts.masterOn; o["masterOff"] = opts.masterOff;
  JsonArray s = o["season"].to<JsonArray>();
  for (uint8_t p : opts.season) s.add(p);
  JsonArray z = o["zone"].to<JsonArray>();
  for (int i = 0; i < hw.count; i++) {
    JsonObject q = ADD_OBJ(z);
    q["cycle"] = opts.zone[i].cycle; q["soak"] = opts.zone[i].soak; q["noMaster"] = opts.zone[i].noMaster != 0;
  }
}
void readZoneOpt(JsonObject o, ZoneOpt& z) {
  z.cycle    = constrain(o["cycle"] | (int)z.cycle, 0, 180);
  z.soak     = constrain(o["soak"]  | (int)z.soak,  0, 240);
  z.noMaster = o["noMaster"] | (z.noMaster != 0);
}
void readOptions(JsonObject o, Options& p) {     // only what is present changes
  p.maxOn     = constrain(o["maxOn"]     | (int)p.maxOn,     0, MAX_OUTPUTS);
  p.maxRun    = constrain(o["maxRun"]    | (int)p.maxRun,    0, 1440);
  p.masterOn  = constrain(o["masterOn"]  | (int)p.masterOn,  0, 60);
  p.masterOff = constrain(o["masterOff"] | (int)p.masterOff, 0, 60);
  for (int i = 0; i < 12; i++) p.season[i] = constrain(o["season"][i] | (int)p.season[i], 0, 200);
}
// GET /api/options    limits, seasonal adjustment, cycle and soak, groups
void handleOptionsGet() {
  JSON_DOC(doc, 8192);
  putOptions(doc.to<JsonObject>());
  doc["master"] = hw.master;
  doc["rainSensor"] = hasRainSensor();
  JsonArray g = doc["groups"].to<JsonArray>();
  for (const Group& q : groups) putGroup(ADD_OBJ(g), q);
  SEND_DOC();
}
// POST /api/options   any of the above. {"id":3,"cycle":5,"soak":20} sets one zone
void handleOptionsPost() {
  READ_BODY(1024);
  int id = doc["id"] | -1;
  if (outUsed(id)) readZoneOpt(doc.as<JsonObject>(), opts.zone[id]);
  else             readOptions(doc.as<JsonObject>(), opts);
  saveOptions();
  updateMaster();
  sendOk();
}

// ═════════════════════════════════════════════════
//  BOARD API — what this chip offers, and the saved layout
// ═════════════════════════════════════════════════
void putOutput(JsonObject o, const OutputCfg& c) {
  o["drv"] = DRIVERS[c.driver].key;
  if (isI2C(c.driver))      o["addr"] = c.addr;
  if (c.driver != DRV_NONE) { o["ch"] = c.ch; o["low"] = c.activeLow != 0; }
}
void putLayout(JsonObject o, const HwConfig& c) {
  o["preset"] = String(c.preset);
  // Held pins this board has wired itself, so the UI can still offer them
  const Preset* p = findPreset(c.preset);
  JsonArray oz = o["ownZone"].to<JsonArray>(), ob = o["ownBus"].to<JsonArray>();
  for (int g = 0; g <= CHIP_MAX_PIN; g++) {
    if (pinClass(g) != PIN_HELD) continue;
    if (presetWires(p, g, false)) oz.add(g);
    if (presetWires(p, g, true))  ob.add(g);
  }
  HwConfig d;
  if (p) hwFromPreset(d, *p);
  o["edited"] = p && (d.count != c.count || memcmp(d.out, c.out, c.count * sizeof(OutputCfg)) != 0);
  o["sda"] = c.sda; o["scl"] = c.scl; o["oledAddr"] = c.oledAddr;
  JsonArray sr = o["sr"].to<JsonArray>();
  for (int k = 0; k < 4; k++) sr.add(c.sr[k]);
  JsonArray a = o["outputs"].to<JsonArray>();
  for (int i = 0; i < c.count; i++) putOutput(ADD_OBJ(a), c.out[i]);
  o["master"] = c.master;
  JsonArray ia = o["inputs"].to<JsonArray>();
  for (const InputCfg& in : c.in) {
    JsonObject q = ADD_OBJ(ia);
    q["act"] = in.action; q["pin"] = in.pin; q["arg"] = in.arg; q["open"] = in.onOpen != 0;
  }
}
uint8_t driverFromKey(const char* k) {
  for (uint8_t d = 0; d < DRV_COUNT; d++) if (!strcmp(DRIVERS[d].key, k)) return d;
  return DRV_COUNT;      // rejected by hwValidate()
}

// GET /api/board            chip, pin list, drivers, saved layout
// GET /api/board?preset=id  one preset, expanded to a full layout
void handleBoardGet() {
  JSON_DOC(doc, 12288);
  if (server.hasArg("preset")) {
    const Preset* p = findPreset(server.arg("preset").c_str());
    if (!p) { server.send(404, "text/plain", "No such preset"); return; }
    HwConfig c; hwFromPreset(c, *p);
    putLayout(doc.to<JsonObject>(), c);
  } else {
    doc["chip"]    = CHIP_NAME;
    doc["model"]   = ESP.getChipModel();
    doc["build"]   = ARDUINO_BOARD;
    doc["flashMB"] = ESP.getFlashChipSize() / 1048576;
    doc["psramKB"] = ESP.getPsramSize() / 1024;
    doc["max"]     = MAX_OUTPUTS;
    doc["problem"] = hwProblem;
    // pins = free to use. hidden = the rest, grouped by reason for the note.
    JsonArray pins   = doc["pins"].to<JsonArray>();
    JsonObject hidden = doc["hidden"].to<JsonObject>();
    for (int g = 0; g <= CHIP_MAX_PIN; g++) {
      const char* why; PinClass c = pinClass(g, &why);
      if (c == PIN_OK) pins.add(g);
      else if (c != PIN_ABSENT) {
        if (hidden[why].isNull()) hidden[why].to<JsonArray>();
        hidden[why].add(g);
      }
    }
#ifdef CHIP_UNLISTED
    doc["unlisted"] = true;
#endif
    JsonArray drv = doc["drivers"].to<JsonArray>();
    for (int d = 0; d < DRV_COUNT; d++) {
      JsonObject o = ADD_OBJ(drv);
      o["key"] = DRIVERS[d].key; o["name"] = DRIVERS[d].name; o["ch"] = DRIVERS[d].channels;
      o["i2c"] = DRIVERS[d].i2c; o["alt"] = DRIVERS[d].altAddr;
    }
    JsonArray pre = doc["presets"].to<JsonArray>();
    for (int i = 0; i < PRESET_COUNT; i++) {
      JsonObject o = ADD_OBJ(pre);
      o["id"] = PRESETS[i].id; o["name"] = PRESETS[i].name; o["count"] = PRESETS[i].count;
    }
    putLayout(doc["layout"].to<JsonObject>(), hw);
  }
  String out; serializeJson(doc, out);
  server.send(200, "application/json", out);
}

bool readLayout(JsonObject doc, HwConfig& c, String& err) {
  JsonArray outs = doc["outputs"].as<JsonArray>();
  if (outs.isNull() || outs.size() > MAX_OUTPUTS) { err = "Bad output list"; return false; }
  memset(&c, 0, sizeof(c));
  c.version  = HW_VERSION;
  c.count    = outs.size();
  c.sda      = constrain(doc["sda"] | -1, -1, 127);   // 127 = no such pin, refused below
  c.scl      = constrain(doc["scl"] | -1, -1, 127);
  c.oledAddr = (doc["oledAddr"] | 0x3C) == 0x3D ? 0x3D : 0x3C;
  c.master   = constrain(doc["master"] | -1, -1, 127);
  for (int k = 0; k < 4; k++) c.sr[k] = constrain(doc["sr"][k] | -1, -1, 127);
  strlcpy(c.preset, doc["preset"] | "", sizeof(c.preset));
  int i = 0;
  for (JsonObject o : outs) {
    c.out[i].driver    = driverFromKey(o["drv"] | "?");
    c.out[i].addr      = constrain(o["addr"] | 0,  0, 255);
    c.out[i].ch        = constrain(o["ch"]   | 255, 0, 255);
    c.out[i].activeLow = o["low"]  | true;
    if (c.out[i].driver == DRV_NONE) c.out[i] = {DRV_NONE, 0, 0, 0};
    i++;
  }
  for (int k = 0; k < MAX_INPUTS; k++) {
    JsonObject o = doc["inputs"][k];
    c.in[k].action = constrain(o["act"] | 0,  0, 255);
    c.in[k].pin    = constrain(o["pin"] | -1, -1, 127);
    c.in[k].arg    = constrain(o["arg"] | 0,  0, 255);
    c.in[k].onOpen = o["open"] | false;
    if (c.in[k].action == IN_NONE) c.in[k] = {-1, IN_NONE, 0, 0};
  }
  return hwValidate(c, oledType != 0, err);
}

// POST /api/board   checks the whole layout, saves it, reboots
void handleBoardPost() {
  READ_BODY(12288);
  HwConfig c;
  String err;
  if (!readLayout(doc.as<JsonObject>(), c, err)) { sendErr(400, err); return; }
  if (!hwSave(c)) { sendErr(500, "Could not write to flash"); return; }
  stopAll();
  server.send(200, "application/json", "{\"ok\":true,\"restart\":true}");
  Serial.println("[Out] Layout saved, rebooting...");
  restartSoon();
}

// ═════════════════════════════════════════════════
//  BACKUP — everything except passwords, the PIN and the weather key
// ═════════════════════════════════════════════════
#define BACKUP_DOC 24576
void handleBackup() {
  JSON_DOC(doc, BACKUP_DOC);
  doc["app"] = "HydraSprink"; doc["version"] = FIRMWARE_VER; doc["chip"] = CHIP_NAME;
  putLayout(doc["layout"].to<JsonObject>(), hw);
  JsonArray n = doc["names"].to<JsonArray>();
  for (int i = 0; i < hw.count; i++) n.add(zones[i].name);
  putOptions(doc["options"].to<JsonObject>());
  JsonArray g = doc["groups"].to<JsonArray>();
  for (const Group& q : groups) putGroup(ADD_OBJ(g), q);
  JsonArray sa = doc["schedules"].to<JsonArray>();
  for (int i = 0; i < scheduleCount; i++) putSchedule(ADD_OBJ(sa), schedules[i]);
  JsonObject st = doc["settings"].to<JsonObject>();
  st["city"] = OWM_CITY; st["country"] = OWM_COUNTRY; st["imperial"] = USE_IMPERIAL; st["oled"] = oledType;
  st["tzOffset"] = TZ_OFFSET; st["tzRule"] = TZ_RULE;
  JsonObject m = st["mqtt"].to<JsonObject>();
  m["on"] = mqttCfg.on; m["ha"] = mqttCfg.ha; m["host"] = mqttCfg.host; m["port"] = mqttCfg.port; m["user"] = mqttCfg.user;
  server.sendHeader("Content-Disposition", "attachment; filename=hydrasprink-backup.json");
  SEND_DOC();
}
// Reads the whole file before changing anything, so a bad file leaves the controller as it was
void handleRestore() {
  READ_BODY(BACKUP_DOC);
  if (String(doc["app"] | "") != "HydraSprink") { sendErr(400, "That is not a HydraSprink backup"); return; }
  static Schedule ns[MAX_SCHEDULES];
  static Group    ng[MAX_GROUPS];
  Options no = opts;
  HwConfig nh;
  String err, note = "";

  uint8_t oledWas = oledType;
  oledType = constrain(doc["settings"]["oled"] | (int)oledType, 0, 2);
  bool sameChip = String(doc["chip"] | "") == CHIP_NAME;
  bool layoutOk = sameChip && readLayout(doc["layout"], nh, err);
  if (!sameChip) note = "Outputs were left alone: the backup is from an " + String(doc["chip"] | "unknown chip") + " and this is an " CHIP_NAME ".";
  if (!layoutOk) oledType = oledWas;
  if (sameChip && !layoutOk) { sendErr(400, "Outputs: " + err); return; }

  JsonArray sa = doc["schedules"], ga = doc["groups"], za = doc["options"]["zone"];
  if (sa.size() > MAX_SCHEDULES || ga.size() > MAX_GROUPS) { oledType = oledWas; sendErr(400, "Too many schedules or groups"); return; }
  int n = 0;
  for (JsonObject o : sa) {
    ns[n] = Schedule();
    if (!readSchedule(o, ns[n], err)) { oledType = oledWas; sendErr(400, "Schedule " + String(n+1) + ": " + err); return; }
    n++;
  }
  memset(ng, 0, sizeof(ng));
  int k = 0;
  for (JsonObject o : ga) {
    if ((o["used"] | false) && !readGroup(o, ng[k], err)) { oledType = oledWas; sendErr(400, "Group " + String(k+1) + ": " + err); return; }
    k++;
  }
  readOptions(doc["options"], no);
  k = 0;
  for (JsonObject o : za) if (k < MAX_OUTPUTS) readZoneOpt(o, no.zone[k++]);

  stopAll();
  if (layoutOk) hwSave(nh);
  opts = no;                          saveOptions();
  memcpy(groups, ng, sizeof(groups)); saveGroups();
  scheduleCount = n;
  for (int i = 0; i < n; i++) schedules[i] = ns[i];
  saveSchedules();
  k = 0;
  for (JsonVariant v : doc["names"].as<JsonArray>()) if (k < MAX_OUTPUTS) { zones[k].name = v.as<String>().substring(0, 32); saveZoneName(k++); }
  JsonObject st = doc["settings"], m = st["mqtt"];
  OWM_CITY = st["city"] | OWM_CITY.c_str(); OWM_COUNTRY = st["country"] | OWM_COUNTRY.c_str();
  USE_IMPERIAL = st["imperial"] | USE_IMPERIAL;
  TZ_OFFSET = constrain(st["tzOffset"] | TZ_OFFSET, -12, 14);
  if (String(st["tzRule"] | "").length() < 48) TZ_RULE = st["tzRule"] | "";
  saveSettings();
  mqttCfg.on = m["on"] | false; mqttCfg.ha = m["ha"] | true; mqttCfg.host = m["host"] | "";
  mqttCfg.port = constrain(m["port"] | 1883, 1, 65535); mqttCfg.user = m["user"] | "";
  saveMqtt();

  { JSON_DOC(r, 512); r["ok"] = true; r["note"] = note; String out; serializeJson(r, out); server.send(200, "application/json", out); }
  Serial.println("[Backup] Restored, rebooting...");
  restartSoon();
}

// GET /api/i2c?sda=21&scl=22&board=id   which expanders / displays answer on these pins
void handleI2CScan() {
  int sda = server.hasArg("sda") ? server.arg("sda").toInt() : hw.sda;
  int scl = server.hasArg("scl") ? server.arg("scl").toInt() : hw.scl;
  String brd = server.hasArg("board") ? server.arg("board") : String(hw.preset);
  if (sda == scl || !pinAllowed(sda, brd.c_str(), true) || !pinAllowed(scl, brd.c_str(), true)) { server.send(400, "text/plain", "Those pins can't be used for I2C"); return; }
  for (int i = 0; i < hw.count; i++)
    if (hw.out[i].driver == DRV_GPIO && (hw.out[i].ch == sda || hw.out[i].ch == scl)) {
      server.send(400, "text/plain", "GPIO " + String(hw.out[i].ch) + " is driving zone " + String(i+1)); return;
    }
  for (int i = 0; i < MAX_INPUTS; i++)
    if (hw.in[i].action != IN_NONE && (hw.in[i].pin == sda || hw.in[i].pin == scl)) { sendErr(400, "GPIO " + String(hw.in[i].pin) + " is used by input " + String(i+1)); return; }
  bool moved = i2cUp && (sda != hw.sda || scl != hw.scl);
  bool temp  = !i2cUp || moved;
  if (moved) Wire.end();
  if (temp)  Wire.begin(sda, scl);

  JSON_DOC(doc, 1024);
  JsonArray a = doc["found"].to<JsonArray>();
  for (int adr = 0x20; adr <= 0x3F; adr++) {
    if (adr == 0x28) adr = 0x38;            // only the ranges expanders and OLEDs use
    Wire.beginTransmission(adr);
    if (Wire.endTransmission() == 0) a.add(adr);
  }
  if (temp)  Wire.end();
  if (moved) Wire.begin((int)hw.sda, (int)hw.scl);
  String out; serializeJson(doc, out);
  server.send(200, "application/json", out);
}

void handleWeatherPost() {
  if (WiFi.status() != WL_CONNECTED) { server.send(503, "text/plain", "Not connected to the internet"); return; }
  if (OWM_API_KEY == "")             { server.send(400, "text/plain", "Add an API key in Settings first"); return; }
  lastWeatherMs = millis();
  fetchWeather();
  sendOk();
}

static bool otaAllowed = false;
void handleOTAUpload() {
  HTTPUpload& u = server.upload();
  if (u.status == UPLOAD_FILE_START) {
    otaAllowed = signedIn(server);
    if (!otaAllowed) return;
    stopAll();                       // timers do not tick during an upload
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) Update.printError(Serial);
  }
  if (!otaAllowed) return;
  esp_task_wdt_reset();              // the upload runs inside one loop() pass
  if      (u.status==UPLOAD_FILE_WRITE)  { if(Update.write(u.buf,u.currentSize)!=u.currentSize) Update.printError(Serial); }
  else if (u.status==UPLOAD_FILE_END)    { if(Update.end(true)) Serial.printf("[OTA] Done: %u bytes\n",u.totalSize); else Update.printError(Serial); }
}
void handleOTAFinish() {
  if (!signedIn(server))                     sendErr(401, "PIN needed");
  else if (!otaAllowed || Update.hasError()) sendErr(500, "Failed");
  else { server.send(200,"text/plain","OK"); restartSoon(); }
}

void handleNotFound() {
  String uri = server.uri();
  int id = uri.substring(uri.lastIndexOf('/')+1).toInt();
  if (server.method()==HTTP_DELETE && !signedIn(server))                    { sendErr(401, "PIN needed"); return; }
  if (server.method()==HTTP_DELETE && uri.startsWith("/api/schedule/"))     { doScheduleDelete(id); return; }
  if (server.method()==HTTP_DELETE && uri.startsWith("/api/group/"))        { doGroupDelete(id); return; }
  server.send(404,"text/plain","Not found");
}

// ═════════════════════════════════════════════════
//  SETUP
// ═════════════════════════════════════════════════
// Last line of the failsafe: if the program ever hangs for a minute, restart it.
// Every output is switched off at boot.
void startWatchdog() {
#if ESP_IDF_VERSION_MAJOR >= 5
  esp_task_wdt_config_t c = {};
  c.timeout_ms = 60000; c.trigger_panic = true;
  if (esp_task_wdt_reconfigure(&c) != ESP_OK) esp_task_wdt_init(&c);
#else
  esp_task_wdt_init(60, true);
#endif
  esp_task_wdt_add(NULL);
}

void setup() {
  Serial.begin(115200);
  Serial.println("\n[Boot] HydraSprink v" FIRMWARE_VER);

  loadSettings();
  loadPin();
  loadMqtt();
  loadWatering();
  loadOutputs();
  loadZoneNames();
  loadSchedules();
  for (int i = 0; i < MAX_SCHEDULES; i++) lastFiredMin[i] = -1;
  Serial.printf("[Storage] %d schedule(s)\n", scheduleCount);

  initOLED();   // before WiFi so splash shows during connect

  connectWiFi();

  // Show IP on OLED after WiFi connects
  if (oled) {
    oled->clearDisplay();
    oled->setTextSize(1);
    oled->setCursor(0, 0); oled->print(WiFi.status()==WL_CONNECTED ? "WiFi OK" : "WiFi setup");
    oled->setCursor(0, 12);
    oled->print(WiFi.status()==WL_CONNECTED ? WiFi.localIP().toString() : "AP: HydraSprink_AP");
    oled->display();
    delay(1500);
  }

  startClock();

  static const char* keep[] = {"Cookie"};
  server.collectHeaders(keep, 1);

  // Open: the page itself holds no settings, and it needs to show the PIN screen
  server.on("/",                     HTTP_GET,  handleRoot);
  server.on("/icon.png",             HTTP_GET,  handleIcon);
  server.on("/manifest.webmanifest", HTTP_GET,  handleManifest);
  server.on("/api/login",            HTTP_POST, handleLogin);
  // Everything else needs the PIN, if one is set
  server.on("/api/pin",      HTTP_POST, locked(handlePinPost));
  server.on("/api/status",   HTTP_GET,  locked(handleStatus));
  server.on("/api/settings", HTTP_GET,  locked(handleSettingsGet));
  server.on("/api/settings", HTTP_POST, locked(handleSettingsPost));
  server.on("/api/zone",     HTTP_POST, locked(handleZonePost));
  server.on("/api/schedule", HTTP_POST, locked(handleSchedulePost));
  server.on("/api/group",    HTTP_POST, locked(handleGroupPost));
  server.on("/api/options",  HTTP_GET,  locked(handleOptionsGet));
  server.on("/api/options",  HTTP_POST, locked(handleOptionsPost));
  server.on("/api/board",    HTTP_GET,  locked(handleBoardGet));
  server.on("/api/board",    HTTP_POST, locked(handleBoardPost));
  server.on("/api/i2c",      HTTP_GET,  locked(handleI2CScan));
  server.on("/api/weather",  HTTP_POST, locked(handleWeatherPost));
  server.on("/api/backup",   HTTP_GET,  locked(handleBackup));
  server.on("/api/restore",  HTTP_POST, locked(handleRestore));
  server.on("/api/ota",      HTTP_POST, handleOTAFinish, handleOTAUpload);   // checks the PIN itself
  server.onNotFound(handleNotFound);

  server.begin();
  bootMs = lastSecondMs = millis();
  startWatchdog();
  Serial.println("[Server] Ready");
}

// ═════════════════════════════════════════════════
//  LOOP
// ═════════════════════════════════════════════════
void loop() {
  esp_task_wdt_reset();
  server.handleClient();
  unsigned long now = millis();
  pollInputs(now);
  pollSerialReset();

  if (now - lastSecondMs >= 1000) {
    // Catch up second by second, so a slow weather call can't make zones run long
    while (now - lastSecondMs >= 1000) {
      lastSecondMs += 1000;
      wateringTick();
    }
    updateSchedules();
    retryWiFi(now);
  }

  if (now - lastRefreshMs >= 5000) {
    lastRefreshMs = now;
    outputsRefresh();
  }
  mqttLoop(now);

  if (!firstFetchDone && (now - bootMs) > 3000UL) {
    firstFetchDone = true; lastWeatherMs = now;
    fetchWeather();
  }

  if (firstFetchDone && (now - lastWeatherMs) > WEATHER_INTERVAL) {
    lastWeatherMs = now;
    fetchWeather();
  }

  // OLED cycle
  if (oled && (now - lastScreenMs) > SCREEN_MS) {
    lastScreenMs = now;
    idleScreen++;
    updateOLED();
  }
}