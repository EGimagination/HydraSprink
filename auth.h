/****************************************************
   auth.h — optional PIN for the web page and API

   The PIN is stored salted and hashed. Signing in hands the browser a random
   token in a cookie, so the PIN is typed once per phone or computer.
   Traffic on the local network is not encrypted, so use a PIN you don't use
   anywhere else.

   Forgot it? Type  resetpin  in the Serial Monitor (115200 baud).
****************************************************/
#pragma once
#include <WebServer.h>
#include <Preferences.h>
#include <esp_random.h>

// ─────────────────────────────────────────────────
//  SHA-256 (the ESP-IDF one moves between core versions)
// ─────────────────────────────────────────────────
static inline uint32_t rotr32(uint32_t x, int n) { return x >> n | x << (32 - n); }

String sha256Hex(const String& in) {
  static const uint32_t K[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
  uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
  size_t len = in.length(), total = ((len + 8) / 64 + 1) * 64;
  for (size_t off = 0; off < total; off += 64) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
      w[i] = 0;
      for (int b = 0; b < 4; b++) {
        size_t p = off + i * 4 + b;
        uint8_t c = p < len ? (uint8_t)in[p] : p == len ? 0x80
                  : p >= total - 8 ? (uint8_t)((uint64_t)len * 8 >> (8 * (total - 1 - p))) : 0;
        w[i] = w[i] << 8 | c;
      }
    }
    for (int i = 16; i < 64; i++)
      w[i] = w[i-16] + (rotr32(w[i-15],7) ^ rotr32(w[i-15],18) ^ w[i-15] >> 3)
           + w[i-7]  + (rotr32(w[i-2],17) ^ rotr32(w[i-2],19)  ^ w[i-2] >> 10);
    uint32_t v[8]; memcpy(v, h, sizeof(v));
    for (int i = 0; i < 64; i++) {
      uint32_t t1 = v[7] + (rotr32(v[4],6) ^ rotr32(v[4],11) ^ rotr32(v[4],25)) + ((v[4] & v[5]) ^ (~v[4] & v[6])) + K[i] + w[i];
      uint32_t t2 = (rotr32(v[0],2) ^ rotr32(v[0],13) ^ rotr32(v[0],22)) + ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]));
      for (int k = 7; k > 0; k--) v[k] = v[k-1];
      v[4] += t1; v[0] = t1 + t2;
    }
    for (int i = 0; i < 8; i++) h[i] += v[i];
  }
  char out[65];
  for (int i = 0; i < 8; i++) snprintf(out + i * 8, 9, "%08lx", (unsigned long)h[i]);
  return out;
}

// ─────────────────────────────────────────────────
//  PIN
// ─────────────────────────────────────────────────
static String pinSalt, pinHash, pinToken;
static uint8_t       pinFails  = 0;
static unsigned long pinLockMs = 0;
#define PIN_TRIES   5
#define PIN_LOCK_MS 60000UL

static String randomHex() {
  char b[33];
  for (int i = 0; i < 4; i++) snprintf(b + i * 8, 9, "%08lx", (unsigned long)esp_random());
  return b;
}
bool pinSet() { return pinHash.length() > 0; }
void loadPin() {
  Preferences p; p.begin("pin", true);
  pinSalt = p.getString("salt", ""); pinHash = p.getString("hash", ""); pinToken = p.getString("tok", "");
  p.end();
}
void savePin(const String& pin) {        // "" removes it. Either way every device is signed out.
  pinSalt = randomHex(); pinToken = randomHex();
  pinHash = pin.length() ? sha256Hex(pinSalt + pin) : String("");
  Preferences p; p.begin("pin", false);
  p.putString("salt", pinSalt); p.putString("hash", pinHash); p.putString("tok", pinToken);
  p.end();
  pinFails = 0;
}
bool pinLocked() {
  if (pinFails < PIN_TRIES) return false;
  if (millis() - pinLockMs < PIN_LOCK_MS) return true;
  pinFails = 0;
  return false;
}
bool pinMatches(const String& pin) {
  if (sha256Hex(pinSalt + pin) == pinHash) { pinFails = 0; return true; }
  if (++pinFails >= PIN_TRIES) pinLockMs = millis();
  return false;
}
void sendPinCookie(WebServer& s) {
  s.sendHeader("Set-Cookie", "hs=" + pinToken + "; Path=/; Max-Age=31536000; HttpOnly; SameSite=Strict");
}
bool signedIn(WebServer& s) {
  if (!pinSet()) return true;
  String c = "; " + s.header("Cookie") + ";";
  return c.indexOf("; hs=" + pinToken + ";") >= 0;
}
void pollSerialReset() {
  static String line;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (line == "resetpin") { savePin(""); Serial.println("[PIN] Removed"); }
      line = "";
    } else if (line.length() < 20) line += c;
  }
}
