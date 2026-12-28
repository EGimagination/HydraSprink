/****************************************************
   weather.h — OpenWeatherMap conditions and 5-day forecast,
   and the decision to skip schedules

   Schedules are skipped while any of these is true:
     - someone pressed Skip (skipActive)
     - a wired rain sensor is wet
     - it is raining now
     - rain is in the forecast within the look-ahead (rainAhead, rainChance)

   Both calls are in OpenWeatherMap's free plan.
****************************************************/
#pragma once
#include "watering.h"
#include <HTTPClient.h>
#include <time.h>

extern String OWM_API_KEY, OWM_CITY, OWM_COUNTRY;      // in HydraSprink.ino

#define RAIN_SKIP_MM     0.0f         // rain in the last hour above this counts as raining; 0 = any
#define WEATHER_INTERVAL 600000UL     // current conditions every 10 minutes
#define FORECAST_INTERVAL 1800000UL   // forecast every 30 minutes
#define RAIN_STALE_MS    7200000UL    // ignore conditions older than 2 hours (service unreachable)
#define FC_STALE_MS      21600000UL   // and a forecast older than 6 hours
#define FC_SLOTS         40           // 5 days in 3-hour steps
#define FC_STEP          10800        // seconds in a step
#define SKIP_MAX_S       2592000L     // a manual skip can reach 30 days ahead

// ── What the service last said (always metric) ──────
struct {
  float    tempC       = 0;
  float    humidity    = 0;
  float    rainMm      = 0;           // last hour
  float    windMs      = 0;
  uint16_t id          = 0;           // condition code, 0 = nothing yet
  bool     night       = false;
  String   description = "No data";
} weather;

struct FcSlot { uint32_t at; int16_t t10; uint16_t id, mm10; uint8_t pop, night; };   // tenths of a degree, tenths of a mm
FcSlot fc[FC_SLOTS];
int    fcCount = 0;

String        wxError        = "";    // what went wrong, or ""
uint32_t      wxRev          = 0;     // changes when /api/forecast is worth reading again
unsigned long lastWeatherMs  = 0;
unsigned long lastWeatherOk  = 0;     // last successful fetch
unsigned long lastForecastMs = 0;
unsigned long lastForecastOk = 0;
bool          firstFetchDone = false;
bool          forecastDue    = false;
unsigned long bootMs         = 0;

// ── Settings ────────────────────────────────────────
int      rainAhead  = 120;            // hours to look ahead; 0 = only rain now, -1 = never skip for weather
int      rainChance = 0;              // ignore forecast rain less likely than this (percent)
uint32_t skipTo     = 0;              // schedules are skipped by hand until this time

bool clockNow(time_t& t) {
  struct tm ti;
  if (!getLocalTime(&ti, 0)) return false;
  t = mktime(&ti);
  return true;
}
String clockText(time_t t, const char* fmt) {
  struct tm ti; char b[32];
  localtime_r(&t, &ti);
  strftime(b, sizeof(b), fmt, &ti);
  return b;
}
static bool isFresh(unsigned long okMs, unsigned long limit) { return okMs != 0 && millis() - okMs < limit; }

// ═════════════════════════════════════════════════
//  SKIP DECISION
// ═════════════════════════════════════════════════
// Condition codes: 2xx thunderstorm, 3xx drizzle, 5xx rain, 6xx snow
static bool wetCode(uint16_t id) { int g = id / 100; return g == 2 || g == 3 || g == 5 || g == 6; }

struct { uint8_t kind = 0; bool snow = false; uint8_t pop = 0; uint32_t at = 0; } wxRain;   // kind: 0 dry, 1 now, 2 forecast

void updateRain() {                   // once a second, and after anything it depends on changes
  wxRain.kind = 0;
  if (rainAhead < 0) return;
  if (isFresh(lastWeatherOk, RAIN_STALE_MS)
      && (weather.rainMm > RAIN_SKIP_MM || (RAIN_SKIP_MM <= 0 && wetCode(weather.id)))) {
    wxRain.kind = 1; wxRain.snow = weather.id / 100 == 6;
    return;
  }
  time_t now;
  if (!rainAhead || !isFresh(lastForecastOk, FC_STALE_MS) || !clockNow(now)) return;
  for (int i = 0; i < fcCount; i++) {
    const FcSlot& s = fc[i];
    if ((time_t)s.at + FC_STEP <= now) continue;
    if ((time_t)s.at >= now + rainAhead * 3600L) break;
    if (s.pop < rainChance || !(wetCode(s.id) || s.mm10)) continue;
    wxRain.kind = 2; wxRain.snow = s.id / 100 == 6; wxRain.pop = s.pop; wxRain.at = s.at;
    return;
  }
}
bool rainActive() { return rainSensorWet() || wxRain.kind; }
String rainReason() {
  if (rainSensorWet())  return "Rain sensor is wet";
  if (wxRain.kind == 1) return wxRain.snow ? "Snowing now" : "Raining now";
  if (wxRain.kind == 2) return String(wxRain.snow ? "Snow" : "Rain") + " forecast " + clockText(wxRain.at, "%a %H:%M") + ", " + String(wxRain.pop) + "%";
  return "";
}

bool skipActive() { time_t now; return skipTo && clockNow(now) && (uint32_t)now < skipTo; }
// Skips for this many hours from now, or on top of the skip already set. 0 = stop skipping
bool setSkip(int hours, bool add) {
  time_t now;
  if (!hours) skipTo = 0;
  else {
    if (!clockNow(now)) return false;
    uint32_t start = now, from = add && skipTo > start ? skipTo : start;
    uint32_t want = from + (uint32_t)hours * 3600, limit = start + (uint32_t)SKIP_MAX_S;
    skipTo = want < limit ? want : limit;
  }
  Preferences p; p.begin("hydra", false); p.putInt("skipTo", (int)skipTo); p.end();   // survives a power cut
  return true;
}
// Why a schedule would be skipped right now, or ""
String skipReason() { return skipActive() ? "Skipped by hand" : rainReason(); }

// ═════════════════════════════════════════════════
//  FETCHING
// ═════════════════════════════════════════════════
static String urlText(const String& s) {                // "San Jose" -> "San%20Jose"
  String o; char b[4];
  for (size_t i = 0; i < s.length(); i++) {
    unsigned char c = s[i];
    if (isalnum(c) || c == '-' || c == '.' || c == '_') o += (char)c;
    else { snprintf(b, sizeof(b), "%%%02X", c); o += b; }
  }
  return o;
}
// Reads one call into doc, keeping only what the filter names. Returns the HTTP code, or 0 for a cut-off answer
static int owmGet(const char* call, JsonDocument& doc, JsonDocument& filter) {
  String url = "http://api.openweathermap.org/data/2.5/" + String(call) + "?q="
             + urlText(OWM_CITY) + "," + urlText(OWM_COUNTRY)
             + "&appid=" + urlText(OWM_API_KEY) + "&units=metric";
  // Passing our own plain client keeps the unused HTTPS stack out of the build
  WiFiClient client;
  HTTPClient http;
  http.begin(client, url); http.setTimeout(5000);
  http.useHTTP10(true);                                 // no chunked answers, so the JSON can be read as it arrives
  int code = http.GET();
  if (code == 200 && deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter))) code = 0;
  http.end();
  wxError = code == 200 ? ""
          : code == 401 ? "OpenWeatherMap did not accept the key. A new key can take a couple of hours to start working."
          : code == 404 ? "OpenWeatherMap does not know that city. Check the city and country code."
          : code == 429 ? "Too many weather requests on this key. It will try again."
          : code <= 0   ? "No answer from OpenWeatherMap. It will try again."
          : "OpenWeatherMap error " + String(code) + ". It will try again.";
  if (code != 200) Serial.printf("[Weather] %s failed, code %d\n", call, code);
  return code;
}
static bool nightIcon(const char* icon) { return icon && strlen(icon) == 3 && icon[2] == 'n'; }

void fetchWeather() {
  if (WiFi.status() != WL_CONNECTED || OWM_API_KEY == "") return;
  JSON_DOC(f, 512); JSON_DOC(doc, 2048);
  f["main"]["temp"] = true; f["main"]["humidity"] = true; f["wind"]["speed"] = true; f["rain"]["1h"] = true;
  f["weather"][0]["id"] = true; f["weather"][0]["description"] = true; f["weather"][0]["icon"] = true;
  int code = owmGet("weather", doc, f);
  if (code == 200) {
    JsonObject c = doc["weather"][0];
    weather.tempC       = doc["main"]["temp"]     | 0.0f;
    weather.humidity    = doc["main"]["humidity"] | 0.0f;
    weather.windMs      = doc["wind"]["speed"]    | 0.0f;
    weather.rainMm      = doc["rain"]["1h"]       | 0.0f;
    weather.id          = c["id"] | 0;
    weather.night       = nightIcon(c["icon"] | "");
    weather.description = c["description"] | "";
    lastWeatherOk = millis();
    Serial.printf("[Weather] %.1fC  Hum:%.0f%%  Rain:%.1fmm  Code:%d\n",
                  weather.tempC, weather.humidity, weather.rainMm, weather.id);
  } else if (!isFresh(lastWeatherOk, RAIN_STALE_MS)) {   // keep showing the last good reading for a while
    weather.id = 0;
    weather.description = code > 0 ? "Error " + String(code) : "No answer";
  }
  wxRev++;
  updateRain();
}

void fetchForecast() {
  if (WiFi.status() != WL_CONNECTED || OWM_API_KEY == "") return;
  JSON_DOC(f, 768); JSON_DOC(doc, 16384);
  JsonObject e = f["list"][0].to<JsonObject>();          // one entry stands for all of them
  e["dt"] = true; e["main"]["temp"] = true; e["pop"] = true; e["rain"]["3h"] = true; e["snow"]["3h"] = true;
  e["weather"][0]["id"] = true; e["weather"][0]["icon"] = true;
  if (owmGet("forecast", doc, f) == 200 && doc["list"].size()) {
    fcCount = 0;
    for (JsonObject o : doc["list"].as<JsonArray>()) {
      if (fcCount >= FC_SLOTS) break;
      FcSlot& s = fc[fcCount++];
      JsonObject c = o["weather"][0];
      float mm = (o["rain"]["3h"] | 0.0f) + (o["snow"]["3h"] | 0.0f);
      s.at    = o["dt"] | 0UL;
      s.t10   = lroundf((o["main"]["temp"] | 0.0f) * 10);
      s.id    = c["id"] | 0;
      s.night = nightIcon(c["icon"] | "");
      s.pop   = constrain((int)lroundf((o["pop"] | 0.0f) * 100), 0, 100);
      s.mm10  = mm > 0 ? constrain((int)lroundf(mm * 10), 1, 65535) : 0;
    }
    lastForecastOk = millis();
    Serial.printf("[Weather] Forecast: %d steps\n", fcCount);
  } else {
    lastForecastMs = millis() - FORECAST_INTERVAL;       // try again with the next conditions, not in half an hour
  }
  wxRev++;
  updateRain();
}
void refetchWeather(unsigned long inMs) { firstFetchDone = false; bootMs = millis() + inMs - 3000; }
void forgetWeather() {                // the city or key changed, so what we have is for somewhere else
  lastWeatherOk = lastForecastOk = 0; fcCount = 0;
  weather.id = 0; weather.rainMm = 0; weather.description = "No data"; wxError = "";
  wxRev++; updateRain();
}

// One call per pass, so the web page is never held up by two in a row
void weatherLoop(unsigned long now) {
  if (!firstFetchDone ? now - bootMs > 3000UL && now - bootMs < 0x80000000UL : now - lastWeatherMs > WEATHER_INTERVAL) {
    if (!firstFetchDone || now - lastForecastMs > FORECAST_INTERVAL) forecastDue = true;
    firstFetchDone = true; lastWeatherMs = now;
    fetchWeather();
  } else if (forecastDue) {
    forecastDue = false; lastForecastMs = now;
    fetchForecast();
  }
}

// ═════════════════════════════════════════════════
//  FOR THE WEB PAGE
// ═════════════════════════════════════════════════
// The next 24 hours in steps, and one line per day in the controller's timezone
void putForecast(JsonObject doc) {
  time_t now;
  JsonArray hours = doc["hours"].to<JsonArray>(), days = doc["days"].to<JsonArray>();
  if (!clockNow(now) || !isFresh(lastForecastOk, FC_STALE_MS)) return;
  int today = -1, best = -1, n = 0;
  JsonObject d;
  float hi = 0, lo = 0, mm = 0; int pop = 0; uint16_t id = 0;
  auto close = [&]() { if (today >= 0) { d["hi"] = hi; d["lo"] = lo; d["mm"] = mm; d["pop"] = pop; d["id"] = id; } };
  for (int i = 0; i < fcCount; i++) {
    const FcSlot& s = fc[i];
    if ((time_t)s.at + FC_STEP <= now) continue;
    float t = s.t10 / 10.0f;
    struct tm ti; time_t at = s.at; localtime_r(&at, &ti);
    if (n++ < 8) {
      JsonObject h = ADD_OBJ(hours);
      h["t"] = clockText(at, "%H:%M"); h["temp"] = t; h["id"] = s.id; h["night"] = (bool)s.night; h["pop"] = s.pop; h["mm"] = s.mm10 / 10.0f;
    }
    if (ti.tm_yday != today) {
      close();
      d = ADD_OBJ(days); today = ti.tm_yday; d["day"] = clockText(at, "%a"); d["date"] = clockText(at, "%b %e");
      hi = lo = t; mm = 0; pop = 0; best = -1;
    }
    hi = max(hi, t); lo = min(lo, t); mm += s.mm10 / 10.0f; pop = max(pop, (int)s.pop);
    // The picture for a day: its worst rain or snow, otherwise the sky nearest 1 PM
    int g = s.id / 100, rank = wetCode(s.id) ? (g == 2 ? 4000 : g == 6 ? 3000 : g == 5 ? 2000 : 1000) + s.id % 100 : 24 - abs(ti.tm_hour - 13);
    if (rank > best) { best = rank; id = s.id; }
  }
  close();
}
