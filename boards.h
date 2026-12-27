/****************************************************
   boards.h — what each ESP32 chip can do, and ready-made board layouts

   Two tables live here:

   1. PIN_NOTES  - per chip. Any GPIO not listed is free to use.
                   PIN_HELD = left out of the web UI and refused, because the chip
                              needs it at boot, or for USB or serial. The one
                              exception is a preset for a board whose maker wired
                              a relay or bus to it.
                   PIN_NO   = never usable.
                   The right table is picked at compile time from the board
                   you select in the Arduino IDE.

   2. PRESETS    - ready-made layouts. Only the ones for the flashed chip are
                   compiled in. To add your own board, copy a line and edit it.

   Sources: Espressif ESP-IDF GPIO docs, ESPHome pin validation tables,
   ESPHome device pages (KinCony, Waveshare, LC Technology), LilyGO T-Relay repo.
****************************************************/
#pragma once
#include <Arduino.h>

#define MAX_OUTPUTS 32   // most zones one controller can have

// ─────────────────────────────────────────────────
//  WHERE AN OUTPUT LIVES
// ─────────────────────────────────────────────────
enum OutDriver : uint8_t {
  DRV_NONE     = 0,   // slot kept but not wired (zone numbers never shift)
  DRV_GPIO     = 1,   // pin on the ESP32 itself
  DRV_PCF8574  = 2,   // I2C,  8 outputs per chip
  DRV_PCF8575  = 3,   // I2C, 16 outputs per chip
  DRV_TCA9554  = 4,   // I2C,  8 outputs per chip (also PCA9554)
  DRV_MCP23017 = 5,   // I2C, 16 outputs per chip
  DRV_HC595    = 6,   // shift registers, chained
  DRV_COUNT
};

struct DriverInfo { const char* key; const char* name; uint8_t channels; bool i2c; bool altAddr; };
static const DriverInfo DRIVERS[DRV_COUNT] = {
  // key        name         ch  i2c    also answers at 0x38-0x3F ("A" versions)
  {"none",     "Not used",    0, false, false},
  {"gpio",     "ESP32 pin",   0, false, false},
  {"pcf8574",  "PCF8574",     8, true,  true },
  {"pcf8575",  "PCF8575",    16, true,  false},
  {"tca9554",  "TCA9554",     8, true,  true },
  {"mcp23017", "MCP23017",   16, true,  false},
  {"hc595",    "74HC595",    32, false, false},
};

// ─────────────────────────────────────────────────
//  PIN TABLES
// ─────────────────────────────────────────────────
enum PinClass : uint8_t { PIN_OK = 0, PIN_HELD = 1, PIN_NO = 2, PIN_ABSENT = 3 };
struct PinNote { int8_t from, to; PinClass cls; const char* why; };

// Short reasons, shown as one note under the pin map
#define WHY_BOOT   "boot"          // read or pulsed by the chip at power-up
#define WHY_USB    "USB"
#define WHY_SERIAL "serial"
#define WHY_MEMORY "memory"        // flash or PSRAM
#define WHY_INPUT  "input only"
#define WHY_NOPAD  "not on most boards"

#if defined(CONFIG_IDF_TARGET_ESP32)
  #define CHIP_NAME    "ESP32"
  #define CHIP_MAX_PIN 39
  #define DEF_SDA 21
  #define DEF_SCL 22
  static const PinNote PIN_NOTES[] = {
    { 0,  0, PIN_HELD, WHY_BOOT},
    { 1,  1, PIN_HELD, WHY_SERIAL},
    { 2,  2, PIN_HELD, WHY_BOOT},
    { 3,  3, PIN_HELD, WHY_SERIAL},
    { 5,  5, PIN_HELD, WHY_BOOT},
    { 6, 11, PIN_NO,   WHY_MEMORY},
    {12, 12, PIN_HELD, WHY_BOOT},
    {14, 14, PIN_HELD, WHY_BOOT},
    {15, 15, PIN_HELD, WHY_BOOT},
    {20, 20, PIN_ABSENT, ""},
    {24, 24, PIN_ABSENT, ""},
    {28, 31, PIN_ABSENT, ""},
    {34, 39, PIN_NO,   WHY_INPUT},
  };

#elif defined(CONFIG_IDF_TARGET_ESP32S2)
  #define CHIP_NAME    "ESP32-S2"
  #define CHIP_MAX_PIN 46
  #define DEF_SDA 8
  #define DEF_SCL 9
  static const PinNote PIN_NOTES[] = {
    { 0,  0, PIN_HELD, WHY_BOOT},
    {19, 20, PIN_HELD, WHY_USB},
    {22, 25, PIN_ABSENT, ""},
    {26, 32, PIN_NO,   WHY_MEMORY},
    {43, 44, PIN_HELD, WHY_SERIAL},
    {45, 45, PIN_HELD, WHY_BOOT},
    {46, 46, PIN_NO,   WHY_INPUT},
  };

#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  #define CHIP_NAME    "ESP32-S3"
  #define CHIP_MAX_PIN 48
  #define DEF_SDA 8
  #define DEF_SCL 9
  static const PinNote PIN_NOTES[] = {
    { 0,  0, PIN_HELD, WHY_BOOT},
    { 3,  3, PIN_HELD, WHY_BOOT},
    {19, 20, PIN_HELD, WHY_USB},
    {22, 25, PIN_ABSENT, ""},
    {26, 32, PIN_NO,   WHY_MEMORY},
    {33, 37, PIN_HELD, WHY_MEMORY},      // modules with 8 MB PSRAM or more
    {43, 44, PIN_HELD, WHY_SERIAL},
    {45, 45, PIN_HELD, WHY_BOOT},
    {46, 46, PIN_HELD, WHY_BOOT},
  };

#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  #define CHIP_NAME    "ESP32-C3"
  #define CHIP_MAX_PIN 21
  #define DEF_SDA 6        // the usual 8 and 9 are both boot pins
  #define DEF_SCL 7
  static const PinNote PIN_NOTES[] = {
    { 2,  2, PIN_HELD, WHY_BOOT},
    { 8,  8, PIN_HELD, WHY_BOOT},
    { 9,  9, PIN_HELD, WHY_BOOT},
    {11, 11, PIN_NO,   WHY_MEMORY},
    {12, 17, PIN_NO,   WHY_MEMORY},
    {18, 19, PIN_HELD, WHY_USB},
    {20, 21, PIN_HELD, WHY_SERIAL},
  };

#elif defined(CONFIG_IDF_TARGET_ESP32C5)
  #define CHIP_NAME    "ESP32-C5"
  #define CHIP_MAX_PIN 28
  #define DEF_SDA 0
  #define DEF_SCL 1
  static const PinNote PIN_NOTES[] = {
    { 2,  3, PIN_HELD, WHY_BOOT},
    { 7,  7, PIN_HELD, WHY_BOOT},
    {11, 12, PIN_HELD, WHY_SERIAL},
    {13, 14, PIN_HELD, WHY_USB},
    {16, 22, PIN_NO,   WHY_MEMORY},
    {25, 27, PIN_HELD, WHY_BOOT},
    {28, 28, PIN_HELD, WHY_BOOT},
  };

#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  #define CHIP_NAME    "ESP32-C6"
  #define CHIP_MAX_PIN 30
  #define DEF_SDA 23
  #define DEF_SCL 22
  static const PinNote PIN_NOTES[] = {
    { 4,  5, PIN_HELD, WHY_BOOT},
    { 8,  8, PIN_HELD, WHY_BOOT},
    { 9,  9, PIN_HELD, WHY_BOOT},
    {10, 11, PIN_HELD, WHY_NOPAD},
    {12, 13, PIN_HELD, WHY_USB},
    {14, 14, PIN_NO,   WHY_NOPAD},
    {15, 15, PIN_HELD, WHY_BOOT},
    {16, 17, PIN_HELD, WHY_SERIAL},
    {24, 30, PIN_NO,   WHY_MEMORY},
  };

#elif defined(CONFIG_IDF_TARGET_ESP32H2)
  #error "ESP32-H2 has no Wi-Fi, so HydraSprink cannot run on it."

#else
  // A chip newer than this table. Every pin is offered, so the sketch still runs,
  // and the web UI says to check the datasheet. Add a table above to fix that.
  #define CHIP_UNLISTED
  #define CHIP_NAME    "Unlisted ESP32"
  #define CHIP_MAX_PIN (SOC_GPIO_PIN_COUNT - 1)
  #define DEF_SDA -1
  #define DEF_SCL -1
  static const PinNote PIN_NOTES[] = {
    {-1, -1, PIN_ABSENT, ""},
  };
#endif

// Some pins depend on the exact module, which is only known at run time.
inline PinClass pinClass(int pin, const char** why = nullptr) {
  const char* dummy; if (!why) why = &dummy;
  *why = "";
  if (pin < 0 || pin > CHIP_MAX_PIN) return PIN_ABSENT;

#if defined(CONFIG_IDF_TARGET_ESP32)
  if ((pin == 16 || pin == 17) && (psramFound() || strstr(ESP.getChipModel(), "PICO") != nullptr)) {
    *why = WHY_MEMORY; return PIN_NO;
  }
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  if (pin >= 33 && pin <= 37 && ESP.getPsramSize() >= 8000000UL) {
    *why = WHY_MEMORY; return PIN_NO;
  }
#endif

  for (const PinNote& n : PIN_NOTES)
    if (pin >= n.from && pin <= n.to) { *why = n.why; return n.cls; }
  return PIN_OK;
}

// ─────────────────────────────────────────────────
//  BOARD PRESETS
//
//  GPIO boards:     list = the pins, in zone order.
//  I2C boards:      list = the expander addresses, in zone order.
//  74HC595 boards:  list is unused; sr = {data, clock, latch, enable}.
//  low = true when the relay turns ON with the pin LOW.
// ─────────────────────────────────────────────────
struct Preset {
  const char* id;
  const char* name;
  OutDriver   driver;
  bool        low;
  uint8_t     count;
  int8_t      sda, scl;
  int8_t      sr[4];
  uint8_t     list[16];
};
#define NO_SR {-1, -1, -1, -1}

static const Preset PRESETS[] = {
#if defined(CONFIG_IDF_TARGET_ESP32)
  {"classic-4",  "HydraSprink original (4)",          DRV_GPIO,    true,    4, 21, 22, NO_SR, {16,17,18,19}},
  {"devkit-8",   "Dev board + 8 relays",              DRV_GPIO,    true,    8, 21, 22, NO_SR, {16,17,18,19,23,25,26,27}},
  {"devkit-12",  "Dev board + 12 relays",             DRV_GPIO,    true,   12, 21, 22, NO_SR, {16,17,18,19,23,25,26,27,32,33,4,13}},
  {"devkit-mcp", "Dev board + MCP23017 (16)",         DRV_MCP23017,true,   16, 21, 22, NO_SR, {0x20}},
  {"lc-x4",      "ESP32_Relay X4 (LC Technology)",    DRV_GPIO,    false,  4, 21, 22, NO_SR, {32,33,25,26}},
  {"lc-x8",      "ESP32_Relay X8 (LC Technology)",    DRV_GPIO,    false,  8, 21, 22, NO_SR, {32,33,25,26,27,14,12,13}},
  {"lc-x16",     "ESP32 Relay X16 (74HC595)",         DRV_HC595,   false, 16, 21, 22, {14,13,12,5}, {}},
  {"trelay-4",   "LilyGO T-Relay, 4 channel",         DRV_GPIO,    false,  4, -1, -1, NO_SR, {21,19,18,5}},
  {"trelay-8",   "LilyGO T-Relay, 8 channel",         DRV_GPIO,    false,  8, -1, -1, NO_SR, {33,32,13,12,21,19,18,5}},
  {"kc868-a4",   "KinCony KC868-A4",                  DRV_GPIO,    false,  4, -1, -1, NO_SR, {2,15,5,4}},
  {"kc868-a6",   "KinCony KC868-A6",                  DRV_PCF8574, true,    6,  4, 15, NO_SR, {0x24}},
  {"kc868-a8",   "KinCony KC868-A8",                  DRV_PCF8574, true,    8,  4,  5, NO_SR, {0x24}},
  {"kc868-a16",  "KinCony KC868-A16",                 DRV_PCF8574, true,   16,  4,  5, NO_SR, {0x24,0x25}},
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  {"devkit-8",   "Dev board + 8 relays",              DRV_GPIO,    true,    8,  8,  9, NO_SR, {4,5,6,7,15,16,17,18}},
  {"devkit-16",  "Dev board + 16 relays",             DRV_GPIO,    true,   16,  8,  9, NO_SR, {4,5,6,7,15,16,17,18,10,11,12,13,14,21,1,2}},
  {"devkit-mcp", "Dev board + MCP23017 (16)",         DRV_MCP23017,true,   16,  8,  9, NO_SR, {0x20}},
  {"ws-6ch",     "Waveshare ESP32-S3-Relay-6CH",      DRV_GPIO,    false,  6, -1, -1, NO_SR, {1,2,41,42,45,46}},
  {"ws-8ro",     "Waveshare ESP32-S3-ETH-8DI-8RO",    DRV_TCA9554, false,  8, 42, 41, NO_SR, {0x20}},
  {"trelay-s3",  "LilyGO T-Relay S3, 6 channel",      DRV_HC595,   false,  6, -1, -1, {7,5,6,4}, {}},
  {"kc868-a8v3", "KinCony KC868-A8 v3",               DRV_PCF8575, true,    8,  8, 18, NO_SR, {0x22}},
  {"kc868-a16v3","KinCony KC868-A16 v3",              DRV_PCF8574, true,   16,  9, 10, NO_SR, {0x24,0x25}},
#elif defined(CONFIG_IDF_TARGET_ESP32S2)
  {"devkit-8",   "Dev board + 8 relays",              DRV_GPIO,    true,    8,  8,  9, NO_SR, {1,2,3,4,5,6,7,10}},
  {"devkit-12",  "Dev board + 12 relays",             DRV_GPIO,    true,   12,  8,  9, NO_SR, {1,2,3,4,5,6,7,10,11,12,13,14}},
  {"devkit-mcp", "Dev board + MCP23017 (16)",         DRV_MCP23017,true,   16,  8,  9, NO_SR, {0x20}},
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  {"devkit-4",   "Dev board / SuperMini, 4 relays",   DRV_GPIO,    true,    4,  6,  7, NO_SR, {3,4,5,10}},
  {"devkit-8",   "Dev board / SuperMini, 8 relays",   DRV_GPIO,    true,    8, -1, -1, NO_SR, {3,4,5,6,7,10,0,1}},
  {"devkit-mcp", "Dev board + MCP23017 (16)",         DRV_MCP23017,true,   16,  6,  7, NO_SR, {0x20}},
#elif defined(CONFIG_IDF_TARGET_ESP32C5)
  {"devkit-4",   "Dev board + 4 relays",              DRV_GPIO,    true,    4,  0,  1, NO_SR, {4,5,6,8}},
  {"devkit-8",   "Dev board + 8 relays",              DRV_GPIO,    true,    8,  0,  1, NO_SR, {4,5,6,8,9,10,23,24}},
  {"devkit-mcp", "Dev board + MCP23017 (16)",         DRV_MCP23017,true,   16,  0,  1, NO_SR, {0x20}},
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  {"devkit-4",   "Dev board + 4 relays",              DRV_GPIO,    true,    4, 23, 22, NO_SR, {18,19,20,21}},
  {"devkit-8",   "Dev board + 8 relays",              DRV_GPIO,    true,    8, 23, 22, NO_SR, {18,19,20,21,0,1,2,3}},
  {"devkit-mcp", "Dev board + MCP23017 (16)",         DRV_MCP23017,true,   16, 23, 22, NO_SR, {0x20}},
#endif
  {"blank",      "Blank (build your own)",            DRV_GPIO,    true,    0, DEF_SDA, DEF_SCL, NO_SR, {}},
};
static const int PRESET_COUNT = sizeof(PRESETS) / sizeof(PRESETS[0]);

inline const Preset* findPreset(const char* id) {
  for (int i = 0; i < PRESET_COUNT; i++) if (!strcmp(PRESETS[i].id, id)) return &PRESETS[i];
  return nullptr;
}

// Held pins are only allowed where the chosen board has them wired:
// as a zone if the preset lists them, as a bus pin if the preset uses them for that.
inline bool presetWires(const Preset* p, int pin, bool bus) {
  if (!p || pin < 0) return false;
  if (bus) {
    if (pin == p->sda || pin == p->scl) return true;
    for (int8_t q : p->sr) if (q == pin) return true;
    return false;
  }
  if (p->driver == DRV_GPIO) for (int i = 0; i < p->count; i++) if (p->list[i] == pin) return true;
  return false;
}
inline bool pinAllowed(int pin, const char* board, bool bus) {
  PinClass c = pinClass(pin);
  return c == PIN_OK || (c == PIN_HELD && presetWires(findPreset(board), pin, bus));
}
