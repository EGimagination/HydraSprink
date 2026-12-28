/****************************************************
   outputs.h — drives every zone, wherever its relay is wired

   The rest of the sketch only calls:
     outputsBegin()       claim the hardware, everything OFF
     outputSet(i, on)     switch output i; false if the hardware did not answer
     outputsRefresh()     re-send expander state (recovers from a power dip)
     outputOnline(i)      is the hardware behind output i answering?
     hwValidate(...)      check a layout before it is saved
****************************************************/
#pragma once
#include <Wire.h>
#include <Preferences.h>
#include <driver/gpio.h>
#include "boards.h"

// ─────────────────────────────────────────────────
//  SAVED LAYOUT
// ─────────────────────────────────────────────────
struct OutputCfg {
  uint8_t driver;     // OutDriver
  uint8_t addr;       // I2C address (expanders only)
  uint8_t ch;         // GPIO number, or channel on the expander / shift chain
  uint8_t activeLow;  // 1 = ON when LOW
};

#define MAX_INPUTS 4
enum InAction : uint8_t {
  IN_NONE = 0,
  IN_RAIN,        // rain sensor: skips schedules and stops scheduled watering
  IN_STOP,        // stop everything
  IN_ZONE,        // toggle zone `arg`
  IN_GROUP,       // start or stop group `arg`
  IN_COUNT
};
struct InputCfg {
  int8_t  pin;        // contact between this pin and GND
  uint8_t action;     // InAction
  uint8_t arg;        // zone or group number, from 0
  uint8_t onOpen;     // 1 = acts when the contact opens (most rain sensors)
};

struct HwConfig {
  uint8_t   version;
  uint8_t   count;                 // zones in use, including DRV_NONE slots
  int8_t    sda, scl;
  uint8_t   oledAddr;
  int8_t    sr[4];                 // 74HC595: data, clock, latch, enable (-1 = none)
  char      preset[19];
  OutputCfg out[MAX_OUTPUTS];
  // added in version 2
  int8_t    master;                // output that drives the master valve or pump, -1 = none
  InputCfg  in[MAX_INPUTS];
};
#define HW_VERSION 2
#define HW_V1_SIZE offsetof(HwConfig, master)

HwConfig hw;                       // the layout in use
String   hwProblem = "";           // set when the saved layout cannot be used

enum { SR_DATA = 0, SR_CLOCK, SR_LATCH, SR_ENABLE };

inline bool isI2C(uint8_t drv) { return drv < DRV_COUNT && DRIVERS[drv].i2c; }

void hwFromPreset(HwConfig& c, const Preset& p) {
  memset(&c, 0, sizeof(c));
  c.version  = HW_VERSION;
  c.count    = p.count;
  c.sda      = p.sda;
  c.scl      = p.scl;
  c.oledAddr = 0x3C;
  c.master   = -1;
  for (InputCfg& in : c.in) in.pin = -1;
  memcpy(c.sr, p.sr, sizeof(c.sr));
  strlcpy(c.preset, p.id, sizeof(c.preset));
  uint8_t per = isI2C(p.driver) ? DRIVERS[p.driver].channels : 0;
  for (int i = 0; i < p.count; i++) {
    OutputCfg& o = c.out[i];
    o.driver    = p.driver;
    o.activeLow = p.low;
    if (per)                       { o.addr = p.list[i / per]; o.ch = i % per; }
    else if (p.driver == DRV_GPIO) { o.ch = p.list[i]; }
    else                           { o.ch = i; }
  }
}

// Short label shown on zone cards and in error messages
String outputLabel(const OutputCfg& o) {
  char b[28];
  if (o.driver == DRV_NONE)       return "Not used";
  if (o.driver == DRV_GPIO)       snprintf(b, sizeof(b), "GPIO %d", o.ch);
  else if (o.driver == DRV_HC595) snprintf(b, sizeof(b), "74HC595 Q%d", o.ch);
  else                            snprintf(b, sizeof(b), "0x%02X P%d", o.addr, o.ch);
  return b;
}

// ─────────────────────────────────────────────────
//  VALIDATION — the one place that decides if a layout is safe to run
// ─────────────────────────────────────────────────
static bool claimPin(uint64_t& used, int pin, const char* board, bool bus, const String& who, String& err) {
  const char* why;
  PinClass c = pinClass(pin, &why);
  if (c == PIN_ABSENT) { err = who + ": GPIO " + String(pin) + " does not exist on " CHIP_NAME; return false; }
  if (!pinAllowed(pin, board, bus)) { err = who + ": GPIO " + String(pin) + " is not available (" + why + ")"; return false; }
  if (used & (1ULL << pin)) { err = who + ": GPIO " + String(pin) + " is already in use";       return false; }
  used |= 1ULL << pin;
  return true;
}

bool hwValidate(const HwConfig& c, bool oledOn, String& err) {
  if (c.count > MAX_OUTPUTS) { err = "Too many outputs (max " + String(MAX_OUTPUTS) + ")"; return false; }

  bool needI2C = oledOn, needSR = false;
  for (int i = 0; i < c.count; i++) {
    if (c.out[i].driver >= DRV_COUNT) { err = "Zone " + String(i+1) + ": unknown output type"; return false; }
    needI2C |= isI2C(c.out[i].driver);
    needSR  |= c.out[i].driver == DRV_HC595;
  }

  uint64_t used = 0;
  if (needI2C) {
    if (c.sda < 0 || c.scl < 0) { err = "Set the I2C SDA and SCL pins first"; return false; }
    if (!claimPin(used, c.sda, c.preset, true, "I2C SDA", err) || !claimPin(used, c.scl, c.preset, true, "I2C SCL", err)) return false;
  }
  if (needSR) {
    static const char* const N[4] = {"74HC595 data", "74HC595 clock", "74HC595 latch", "74HC595 enable"};
    for (int k = 0; k < 4; k++) {
      if (c.sr[k] < 0) {
        if (k == SR_ENABLE) continue;   // optional
        err = String(N[k]) + " pin is not set"; return false;
      }
      if (!claimPin(used, c.sr[k], c.preset, true, N[k], err)) return false;
    }
  }

  for (int i = 0; i < c.count; i++) {
    const OutputCfg& o = c.out[i];
    String who = "Zone " + String(i+1);
    if (o.driver == DRV_NONE) continue;
    if (o.driver == DRV_GPIO) { if (!claimPin(used, o.ch, c.preset, false, who, err)) return false; continue; }

    const DriverInfo& d = DRIVERS[o.driver];
    if (o.ch >= d.channels) { err = who + ": " + d.name + " has no channel " + String(o.ch); return false; }
    if (d.i2c) {
      bool ok = (o.addr >= 0x20 && o.addr <= 0x27) || (d.altAddr && o.addr >= 0x38 && o.addr <= 0x3F);
      if (!ok) { err = who + ": that address is not valid for a " + d.name; return false; }
      if (oledOn && o.addr == c.oledAddr) { err = who + ": address is already used by the OLED"; return false; }
    }
    for (int j = 0; j < i; j++) {
      const OutputCfg& p = c.out[j];
      if (d.i2c && isI2C(p.driver) && p.addr == o.addr && p.driver != o.driver) {
        err = who + " and zone " + String(j+1) + ": two chip types on one address"; return false;
      }
      if (p.driver == o.driver && p.addr == o.addr && p.ch == o.ch) {
        err = who + ": same output as zone " + String(j+1); return false;
      }
    }
  }

  if (c.master >= 0 && (c.master >= c.count || c.out[c.master].driver == DRV_NONE)) {
    err = "The master valve is set to an output that is not in use"; return false;
  }
  for (int i = 0; i < MAX_INPUTS; i++) {
    const InputCfg& in = c.in[i];
    String who = "Input " + String(i+1);
    if (in.action == IN_NONE) continue;
    if (in.action >= IN_COUNT) { err = who + ": unknown action"; return false; }
    if (in.pin < 0)            { err = who + ": pick a pin"; return false; }
    if (!claimPin(used, in.pin, "", false, who, err)) return false;
    if (in.action == IN_ZONE && (in.arg >= c.count || c.out[in.arg].driver == DRV_NONE || in.arg == c.master)) {
      err = who + ": that zone is not in use"; return false;
    }
  }
  return true;
}

// ─────────────────────────────────────────────────
//  LOAD / SAVE
// ─────────────────────────────────────────────────
bool hwLoad() {                    // false = nothing saved yet
  Preferences p;
  p.begin("hw", true);
  size_t len = p.getBytesLength("cfg");
  bool ok = (len == sizeof(HwConfig) || len == HW_V1_SIZE)
         && p.getBytes("cfg", &hw, sizeof(HwConfig)) == len
         && hw.version == (len == HW_V1_SIZE ? 1 : HW_VERSION) && hw.count <= MAX_OUTPUTS;
  p.end();
  if (ok && hw.version == 1) {     // layout saved by 0.8.0: no master valve or inputs yet
    hw.version = HW_VERSION;
    hw.master  = -1;
    memset(hw.in, 0, sizeof(hw.in));
    for (InputCfg& in : hw.in) in.pin = -1;
  }
  hw.preset[sizeof(hw.preset)-1] = 0;
  return ok;
}
bool hwSave(const HwConfig& c) {
  Preferences p;
  p.begin("hw", false);
  bool ok = p.putBytes("cfg", &c, sizeof(HwConfig)) == sizeof(HwConfig);
  p.end();
  return ok;
}

// ─────────────────────────────────────────────────
//  I2C EXPANDERS
// ─────────────────────────────────────────────────
struct Expander {
  uint8_t  driver, addr;
  uint16_t level;    // what the output pins should be at
  uint16_t mask;     // which channels are ours
  bool     online;
};
static Expander expanders[MAX_OUTPUTS];
static uint8_t  expanderCount = 0;
static uint32_t srLevel       = 0;
static uint8_t  srBytes       = 0;
static bool     i2cUp         = false;

void i2cBegin() {
  if (i2cUp || hw.sda < 0 || hw.scl < 0) return;
  i2cUp = Wire.begin((int)hw.sda, (int)hw.scl);
}
static bool i2cSend(uint8_t addr, const uint8_t* b, size_t n) {
  Wire.beginTransmission(addr);
  Wire.write(b, n);
  return Wire.endTransmission() == 0;
}
static Expander* findExpander(const OutputCfg& o) {
  for (int i = 0; i < expanderCount; i++) if (expanders[i].addr == o.addr) return &expanders[i];
  return nullptr;
}

// Sends levels first and directions second, so nothing switches ON by accident.
static bool expanderPush(Expander& e) {
  uint8_t lo = e.level & 0xFF, hi = e.level >> 8;
  bool ok = false;
  switch (e.driver) {
    case DRV_PCF8574:  { uint8_t b[] = {lo};     ok = i2cSend(e.addr, b, 1); break; }
    case DRV_PCF8575:  { uint8_t b[] = {lo, hi}; ok = i2cSend(e.addr, b, 2); break; }
    case DRV_TCA9554:  {
      uint8_t v[] = {0x01, lo}, d[] = {0x03, (uint8_t)~e.mask};
      ok = i2cSend(e.addr, v, 2) && i2cSend(e.addr, d, 2); break;
    }
    case DRV_MCP23017: {
      uint8_t v[] = {0x14, lo, hi}, d[] = {0x00, (uint8_t)~e.mask, (uint8_t)(~e.mask >> 8)};
      ok = i2cSend(e.addr, v, 3) && i2cSend(e.addr, d, 3); break;
    }
  }
  if (ok != e.online)
    Serial.printf("[Out] %s at 0x%02X %s\n", DRIVERS[e.driver].name, e.addr, ok ? "online" : "NOT ANSWERING");
  return e.online = ok;
}

// ─────────────────────────────────────────────────
//  74HC595 CHAIN — Q0 is the first output of the chip nearest the ESP32
// ─────────────────────────────────────────────────
static void srPush() {
  digitalWrite(hw.sr[SR_LATCH], LOW);
  for (int bit = srBytes * 8 - 1; bit >= 0; bit--) {
    digitalWrite(hw.sr[SR_DATA], (srLevel >> bit) & 1);
    digitalWrite(hw.sr[SR_CLOCK], HIGH);
    digitalWrite(hw.sr[SR_CLOCK], LOW);
  }
  digitalWrite(hw.sr[SR_LATCH], HIGH);
}

// Sets the level BEFORE the pin becomes an output. With pinMode() first, an
// active-low relay clicks ON for a moment at every boot.
static void pinOut(int pin, bool level) {
  gpio_set_level((gpio_num_t)pin, level);
  pinMode(pin, OUTPUT);
  digitalWrite(pin, level);
}

// ─────────────────────────────────────────────────
//  PUBLIC
// ─────────────────────────────────────────────────
void outputsBegin() {
  expanderCount = 0; srLevel = 0; srBytes = 0;

  for (int i = 0; i < hw.count; i++) {
    const OutputCfg& o = hw.out[i];
    bool off = o.activeLow;                       // pin level that means OFF
    if (o.driver == DRV_GPIO) pinOut(o.ch, off);
    else if (o.driver == DRV_HC595) {
      if (off) srLevel |= 1UL << o.ch;
      srBytes = max((int)srBytes, o.ch / 8 + 1);
    }
    else if (isI2C(o.driver)) {
      Expander* e = findExpander(o);
      if (!e) {
        e = &expanders[expanderCount++];
        // Unused PCF857x pins must idle HIGH, or on-board inputs stop working
        bool pcf = o.driver == DRV_PCF8574 || o.driver == DRV_PCF8575;
        *e = {o.driver, o.addr, (uint16_t)(pcf ? 0xFFFF : 0), 0, true};
      }
      e->mask |= 1U << o.ch;
      if (off) e->level |= 1U << o.ch; else e->level &= ~(1U << o.ch);
    }
  }

  if (srBytes) {
    if (hw.sr[SR_ENABLE] >= 0) pinOut(hw.sr[SR_ENABLE], HIGH);   // outputs off while loading
    pinOut(hw.sr[SR_DATA], LOW); pinOut(hw.sr[SR_CLOCK], LOW); pinOut(hw.sr[SR_LATCH], HIGH);
    srPush();
    if (hw.sr[SR_ENABLE] >= 0) digitalWrite(hw.sr[SR_ENABLE], LOW);
  }
  if (expanderCount) {
    i2cBegin();
    for (int i = 0; i < expanderCount; i++) expanderPush(expanders[i]);
  }
}

bool outputSet(int i, bool on) {
  if (i < 0 || i >= hw.count) return false;
  const OutputCfg& o = hw.out[i];
  bool level = o.activeLow ? !on : on;
  if (o.driver == DRV_GPIO) { digitalWrite(o.ch, level); return true; }
  if (o.driver == DRV_HC595) {
    if (level) srLevel |= 1UL << o.ch; else srLevel &= ~(1UL << o.ch);
    srPush();
    return true;
  }
  if (isI2C(o.driver)) {
    Expander* e = findExpander(o);
    if (!e) return false;
    if (level) e->level |= 1U << o.ch; else e->level &= ~(1U << o.ch);
    return expanderPush(*e);
  }
  return false;
}

bool outputOnline(int i) {
  if (i < 0 || i >= hw.count || !isI2C(hw.out[i].driver)) return true;
  Expander* e = findExpander(hw.out[i]);
  return e && e->online;
}

void outputsRefresh() {
  for (int i = 0; i < expanderCount; i++) expanderPush(expanders[i]);
}
