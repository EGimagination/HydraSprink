/****************************************************
   watering.h — decides what runs, in what order, and for how long

   Every start goes through here: buttons on the web page, groups, schedules,
   wired push buttons and MQTT. So the zone limit, the failsafe, the master
   valve and cycle-and-soak apply no matter who asked.

     runZone(z, sec)      a person starts one zone (0 = until stopped)
     runSet(mask, ...)    start several, together or one after another
     stopZone(z) / stopAll() / skipNext()
     wateringTick()       call once per second
     pollInputs()         call often
****************************************************/
#pragma once
#include "outputs.h"

#define MAX_GROUPS 12
#define MAX_JOBS   96
static_assert(MAX_OUTPUTS <= 32, "Group masks hold 32 zones");

enum RunSource : uint8_t { SRC_USER = 0, SRC_GROUP, SRC_SCHED };

// ─────────────────────────────────────────────────
//  STATE
// ─────────────────────────────────────────────────
struct Zone {
  bool    active         = false;
  bool    manualOn       = false;   // started without a duration
  int32_t timerRemaining = 0;       // seconds, 0 = no limit
  int32_t later          = 0;       // seconds still to water after a soak
  int32_t onFor          = 0;       // seconds since it was switched on
  uint8_t src            = SRC_USER;
  uint8_t chain          = 0;       // runs sharing a chain go one at a time
  String  name;
};
Zone zones[MAX_OUTPUTS];

struct ZoneOpt { uint8_t cycle, soak, noMaster; };   // minutes, minutes, flag
struct Options {
  uint8_t  version;
  uint8_t  maxOn;            // zones on at once, 0 = no limit
  uint16_t maxRun;           // failsafe in minutes, 0 = off
  uint8_t  season[12];       // percent for scheduled runs, January first
  uint8_t  masterOn;         // seconds after the zone opens
  uint8_t  masterOff;        // seconds to stay on after the last zone closes
  ZoneOpt  zone[MAX_OUTPUTS];
};
Options opts;

struct Group {
  char     name[25];
  uint8_t  used;
  uint8_t  together;         // 1 = all at once, 0 = one after another
  uint8_t  minutes;          // each zone, when started by hand, button or MQTT
  uint32_t mask;             // bit 0 = zone 1
};
Group groups[MAX_GROUPS];

struct Job {
  uint8_t  zone, src, chain;
  bool     manual;
  int32_t  sec;
  uint32_t notBefore;        // in upSec, used while soaking
};
static Job jobs[MAX_JOBS];
int        jobCount = 0;
uint32_t   upSec    = 0;     // seconds since boot
uint32_t   cfgRev   = 1;     // goes up when names, groups or options change

// ─────────────────────────────────────────────────
//  LOAD / SAVE
// ─────────────────────────────────────────────────
void defaultOptions(Options& o) {
  memset(&o, 0, sizeof(o));
  o.version = 1;
  o.maxRun  = 180;           // the longest run the schedule form allows
  for (uint8_t& p : o.season) p = 100;
}
void loadWatering() {
  Preferences p;
  p.begin("water", true);
  if (p.getBytesLength("opt") != sizeof(opts) || p.getBytes("opt", &opts, sizeof(opts)) != sizeof(opts)) defaultOptions(opts);
  if (p.getBytesLength("grp") != sizeof(groups) || p.getBytes("grp", groups, sizeof(groups)) != sizeof(groups)) memset(groups, 0, sizeof(groups));
  p.end();
}
void saveOptions() { Preferences p; p.begin("water", false); p.putBytes("opt", &opts, sizeof(opts));    p.end(); cfgRev++; }
void saveGroups()  { Preferences p; p.begin("water", false); p.putBytes("grp", groups, sizeof(groups)); p.end(); cfgRev++; }

// ─────────────────────────────────────────────────
//  SMALL HELPERS
// ─────────────────────────────────────────────────
bool outUsed(int z)  { return z >= 0 && z < hw.count && hw.out[z].driver != DRV_NONE; }
bool isZone(int z)   { return outUsed(z) && z != hw.master; }
bool isGroup(int g)  { return g >= 0 && g < MAX_GROUPS && groups[g].used; }
bool isWaiting(int z){ for (int i = 0; i < jobCount; i++) if (jobs[i].zone == z) return true; return false; }
int  activeCount()   { int n = 0; for (int i = 0; i < hw.count; i++) n += zones[i].active; return n; }
uint32_t allZones()  { uint32_t m = 0; for (int i = 0; i < hw.count; i++) if (isZone(i)) m |= 1UL << i; return m; }

static bool chainBusy(uint8_t c) {
  for (int i = 0; i < hw.count; i++) if (zones[i].active && zones[i].chain == c) return true;
  return false;
}
static uint8_t newChain() {
  static uint8_t last = 0;
  for (int tries = 0; tries < 255; tries++) {
    if (++last == 0) last = 1;
    bool taken = chainBusy(last);
    for (int i = 0; i < jobCount && !taken; i++) taken = jobs[i].chain == last;
    if (!taken) break;
  }
  return last;
}
static int32_t capRun(int32_t sec) {              // the failsafe
  int32_t m = opts.maxRun * 60L;
  return !m ? sec : (sec == 0 || sec > m) ? m : sec;
}
static bool addJob(const Job& j, bool front = false) {
  if (jobCount >= MAX_JOBS) { Serial.printf("[Run] Queue full, zone %d dropped\n", j.zone+1); return false; }
  if (front) { memmove(&jobs[1], &jobs[0], jobCount * sizeof(Job)); jobs[0] = j; }
  else       jobs[jobCount] = j;
  jobCount++;
  return true;
}
static void removeJob(int i) { memmove(&jobs[i], &jobs[i+1], (jobCount - i - 1) * sizeof(Job)); jobCount--; }
static void dropJobs(int z)  { for (int i = jobCount - 1; i >= 0; i--) if (jobs[i].zone == z) removeJob(i); }

// ─────────────────────────────────────────────────
//  MASTER VALVE OR PUMP
// ─────────────────────────────────────────────────
bool            masterOn     = false;
static bool     masterWant   = false;
static uint32_t masterSince  = 0;
uint32_t        masterTestTo = 0;

void updateMaster(bool cutNow = false) {
  if (!outUsed(hw.master)) return;
  bool want = false;
  for (int i = 0; i < hw.count; i++) want |= zones[i].active && !opts.zone[i].noMaster;
  if (want != masterWant) { masterWant = want; masterSince = upSec; }

  bool on = masterOn;
  if (want && !on)      on = upSec - masterSince >= opts.masterOn;
  else if (!want && on) on = !cutNow && upSec - masterSince < opts.masterOff;
  if (cutNow) masterTestTo = 0;
  if (upSec < masterTestTo) on = true;
  if (on != masterOn) { masterOn = on; outputSet(hw.master, on); }
}

// ─────────────────────────────────────────────────
//  STARTING AND STOPPING
// ─────────────────────────────────────────────────
static void endZone(int z) {
  zones[z].active = zones[z].manualOn = false;
  zones[z].timerRemaining = zones[z].later = 0;
  zones[z].chain = 0;
  if (outUsed(z)) outputSet(z, false);   // if an expander misses this, outputsRefresh() re-sends it
}
static bool beginZone(int z, int32_t sec, bool manual, uint8_t src, uint8_t chain, int32_t later) {
  if (!outputSet(z, true)) { endZone(z); return false; }
  Zone& q = zones[z];
  q.active = true; q.manualOn = manual; q.timerRemaining = sec;
  q.src = src; q.chain = chain; q.later = later; q.onFor = 0;
  return true;
}
static bool startJob(const Job& j) {
  Zone& q = zones[j.zone];
  if (q.active) {                                   // already on for another reason
    if (q.manualOn) return true;                    // a person is in charge of it
    q.timerRemaining = max(q.timerRemaining, j.sec);
    if (opts.maxRun) q.timerRemaining = max((int32_t)1, min(q.timerRemaining, (int32_t)(opts.maxRun * 60L - q.onFor)));  // extending can't beat the failsafe
    q.chain = j.chain;
    return true;
  }
  int32_t sec = j.sec, later = 0, cycle = opts.zone[j.zone].cycle * 60L;
  if (j.src != SRC_USER && cycle && sec >= cycle + 60) { later = sec - cycle; sec = cycle; }
  return beginZone(j.zone, sec, j.manual, j.src, j.chain, later);
}

// Starts whatever is allowed to start, in order
void pumpQueue() {
  for (int i = 0; i < jobCount; ) {
    Job j = jobs[i];
    bool ready = j.notBefore <= upSec
              && (zones[j.zone].active || !opts.maxOn || activeCount() < opts.maxOn)
              && !(j.chain && chainBusy(j.chain));
    if (!ready) { i++; continue; }
    removeJob(i);
    if (!isZone(j.zone)) continue;
    bool ok = startJob(j);
    Serial.printf("[Run] Zone %d for %lds%s\n", j.zone+1, (long)j.sec, ok ? "" : " FAILED: output is not answering");
  }
  updateMaster();
}

enum RunResult : uint8_t { RUN_FAILED = 0, RUN_STARTED, RUN_WAITING };

RunResult runZone(int z, int32_t sec) {
  if (!isZone(z)) return RUN_FAILED;
  dropJobs(z);
  bool manual = sec == 0;
  sec = capRun(sec);
  if (zones[z].active || !opts.maxOn || activeCount() < opts.maxOn) {
    bool ok = beginZone(z, sec, manual, SRC_USER, 0, 0);
    pumpQueue();
    return ok ? RUN_STARTED : RUN_FAILED;
  }
  return addJob({(uint8_t)z, SRC_USER, 0, manual, sec, 0}, true) ? RUN_WAITING : RUN_FAILED;
}

// Returns how many zones were lined up
int runSet(uint32_t mask, int32_t sec, bool together, uint8_t src) {
  uint8_t chain = together ? 0 : newChain();
  int n = 0;
  sec = capRun(sec);
  for (int z = 0; z < hw.count; z++)
    if ((mask >> z & 1) && isZone(z)) n += addJob({(uint8_t)z, src, chain, false, sec, 0});
  pumpQueue();
  return n;
}
int runGroup(int g, int minutes) {
  if (!isGroup(g)) return 0;
  return runSet(groups[g].mask, (minutes > 0 ? minutes : groups[g].minutes) * 60L, groups[g].together, SRC_GROUP);
}
bool groupBusy(int g) {
  if (!isGroup(g)) return false;
  for (int z = 0; z < hw.count; z++) if ((groups[g].mask >> z & 1) && (zones[z].active || isWaiting(z))) return true;
  return false;
}

void stopZone(int z) {
  if (z < 0 || z >= hw.count) return;
  dropJobs(z);
  if (zones[z].active) endZone(z);
  pumpQueue();
}
void stopGroup(int g) {
  if (!isGroup(g)) return;
  for (int z = 0; z < hw.count; z++) if (groups[g].mask >> z & 1) { dropJobs(z); if (zones[z].active) endZone(z); }
  pumpQueue();
}
void stopAll() {
  jobCount = 0;
  for (int i = 0; i < hw.count; i++) if (i != hw.master) endZone(i);
  updateMaster(true);
}
void stopScheduled() {
  for (int i = jobCount - 1; i >= 0; i--) if (jobs[i].src == SRC_SCHED) removeJob(i);
  for (int i = 0; i < hw.count; i++) if (zones[i].active && zones[i].src == SRC_SCHED) endZone(i);
  pumpQueue();
}
void skipNext() {
  bool any = false;
  for (int i = 0; i < hw.count; i++) if (zones[i].active && zones[i].chain) { endZone(i); any = true; }
  if (!any) for (int i = 0; i < jobCount; i++) jobs[i].notBefore = 0;   // nothing on: cut the soak short
  pumpQueue();
}

void wateringTick() {
  upSec++;
  for (int z = 0; z < hw.count; z++) {
    Zone& q = zones[z];
    if (q.active) q.onFor++;
    if (!q.active || q.timerRemaining <= 0 || --q.timerRemaining > 0) continue;
    if (q.manualOn) Serial.printf("[Run] Zone %d hit the %d min failsafe\n", z+1, opts.maxRun);
    Job rest = {(uint8_t)z, q.src, q.chain, false, q.later, upSec + opts.zone[z].soak * 60UL};
    endZone(z);
    if (rest.sec > 0) addJob(rest);
  }
  pumpQueue();
}

// ─────────────────────────────────────────────────
//  WIRED INPUTS — contact to GND, internal pull-up
// ─────────────────────────────────────────────────
static struct { bool raw, on; unsigned long since; } inState[MAX_INPUTS];

static bool readInput(const InputCfg& c) { return (digitalRead(c.pin) == HIGH) == (c.onOpen != 0); }

void inputsBegin() {
  for (int i = 0; i < MAX_INPUTS; i++) {
    const InputCfg& c = hw.in[i];
    inState[i] = {false, false, 0};
    if (hwProblem.length() || c.action == IN_NONE) continue;
    pinMode(c.pin, INPUT_PULLUP);
    delay(2);                                       // let the pull-up settle
    inState[i].raw = inState[i].on = readInput(c);  // held at power-up is not a press
  }
}
bool rainSensorWet() {
  for (int i = 0; i < MAX_INPUTS; i++) if (hw.in[i].action == IN_RAIN && inState[i].on) return true;
  return false;
}
bool hasRainSensor() {
  for (const InputCfg& c : hw.in) if (c.action == IN_RAIN) return true;
  return false;
}
void pollInputs(unsigned long now) {
  if (hwProblem.length()) return;
  for (int i = 0; i < MAX_INPUTS; i++) {
    const InputCfg& c = hw.in[i];
    if (c.action == IN_NONE) continue;
    bool r = readInput(c);
    if (r != inState[i].raw) { inState[i].raw = r; inState[i].since = now; }
    if (r == inState[i].on || now - inState[i].since < (c.action == IN_RAIN ? 3000UL : 40UL)) continue;
    inState[i].on = r;
    Serial.printf("[In] Input %d %s\n", i+1, r ? "on" : "off");
    if (!r) continue;
    switch (c.action) {
      case IN_RAIN:  stopScheduled(); break;
      case IN_STOP:  stopAll();       break;
      case IN_ZONE:  if (zones[c.arg].active || isWaiting(c.arg)) stopZone(c.arg); else runZone(c.arg, 0); break;
      case IN_GROUP: if (groupBusy(c.arg)) stopGroup(c.arg); else runGroup(c.arg, 0); break;
    }
  }
}
