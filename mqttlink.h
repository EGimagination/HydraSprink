/****************************************************
   mqttlink.h — MQTT, with automatic Home Assistant setup

   Needs the PubSubClient library (Nick O'Leary). To build without it,
   set USE_MQTT to 0 in HydraSprink.ino.

   Topics, with <id> like hydrasprink/hs-a1b2c3 and zones numbered from 1:
     <id>/status            online / offline
     <id>/zone/3/state      ON / OFF
     <id>/zone/3/set        ON, OFF, or a number of minutes
     <id>/group/1/set       ON, OFF, or a number of minutes for each zone
     <id>/stopall/set       anything
     <id>/rain/state        ON while schedules are being skipped
****************************************************/
#pragma once
#include "watering.h"

struct {
  bool     on    = false;
  bool     ha    = true;       // announce to Home Assistant
  String   host  = "";
  uint16_t port  = 1883;
  String   user  = "";
  String   pass  = "";
} mqttCfg;

bool rainActive();             // in HydraSprink.ino

void loadMqtt() {
  Preferences p; p.begin("mqtt", true);
  mqttCfg.on   = p.getBool("on", false);     mqttCfg.ha   = p.getBool("ha", true);
  mqttCfg.host = p.getString("host", "");    mqttCfg.port = p.getInt("port", 1883);
  mqttCfg.user = p.getString("user", "");    mqttCfg.pass = p.getString("pass", "");
  p.end();
}
void saveMqtt() {
  Preferences p; p.begin("mqtt", false);
  p.putBool("on", mqttCfg.on);          p.putBool("ha", mqttCfg.ha);
  p.putString("host", mqttCfg.host);    p.putInt("port", mqttCfg.port);
  p.putString("user", mqttCfg.user);    p.putString("pass", mqttCfg.pass);
  p.end();
}
String deviceId() {
  char b[12];
  snprintf(b, sizeof(b), "hs-%06lx", (unsigned long)(ESP.getEfuseMac() >> 24 & 0xFFFFFF));
  return b;
}

#if USE_MQTT
#include <PubSubClient.h>

static WiFiClient    mqttNet;
static PubSubClient  mqtt(mqttNet);
static String        mqttBase;
static unsigned long mqttTry  = 0, mqttWait = 0;
static uint8_t       mqttSent[MAX_OUTPUTS];     // last state sent, 0xFF = not yet
static uint8_t       mqttRain = 0xFF;
static int           haStep   = 0;              // next Home Assistant entry to announce
static uint32_t      haRev    = 0;

const char* mqttState() {
  return !mqttCfg.on || mqttCfg.host == "" ? "off" : mqtt.connected() ? "connected" : "not connected";
}

static void mqttCommand(char* topic, byte* data, unsigned int len) {
  String t = String(topic).substring(mqttBase.length() + 1), v = "";
  for (unsigned int i = 0; i < len && i < 8; i++) v += (char)data[i];
  if (t == "stopall/set") { stopAll(); return; }
  bool group = t.startsWith("group/");
  if (!group && !t.startsWith("zone/")) return;
  int n = t.substring(t.indexOf('/') + 1).toInt() - 1;
  int minutes = constrain((int)v.toInt(), 0, 1440);
  if (v == "OFF" || v == "0")            { if (group) stopGroup(n); else stopZone(n); }
  else if (v == "ON" || minutes > 0)     { if (group) runGroup(n, minutes); else runZone(n, minutes * 60L); }
}

// Home Assistant reads these and creates the entities by itself
static void haAnnounce(int k) {
  String topic, uid = deviceId();
  JSON_DOC(d, 1536);
  if (k < MAX_OUTPUTS) {
    topic = "homeassistant/switch/" + uid + "/zone" + String(k+1) + "/config";
    if (isZone(k)) {
      String z = "~/zone/" + String(k+1);
      d["name"] = zones[k].name; d["stat_t"] = z + "/state"; d["cmd_t"] = z + "/set"; d["ic"] = "mdi:sprinkler-variant";
    }
  } else if ((k -= MAX_OUTPUTS) < MAX_GROUPS) {
    topic = "homeassistant/button/" + uid + "/group" + String(k+1) + "/config";
    if (isGroup(k)) {
      d["name"] = "Run " + String(groups[k].name); d["cmd_t"] = "~/group/" + String(k+1) + "/set"; d["pl_prs"] = "ON"; d["ic"] = "mdi:playlist-play";
    }
  } else if (k == MAX_GROUPS) {
    topic = "homeassistant/button/" + uid + "/stopall/config";
    d["name"] = "Stop all"; d["cmd_t"] = "~/stopall/set"; d["ic"] = "mdi:stop-circle";
  } else {
    topic = "homeassistant/binary_sensor/" + uid + "/rain/config";
    d["name"] = "Rain skip"; d["stat_t"] = "~/rain/state"; d["ic"] = "mdi:weather-rainy";
  }
  String out = "";                       // empty = remove an entry that no longer exists
  if (!d["name"].isNull()) {
    d["~"] = mqttBase; d["avty_t"] = "~/status";
    d["uniq_id"] = topic.substring(topic.indexOf(uid), topic.lastIndexOf('/'));
    JsonObject dev = d["dev"].to<JsonObject>();
    dev["ids"] = uid; dev["name"] = "HydraSprink"; dev["mf"] = "EGimagination"; dev["mdl"] = CHIP_NAME; dev["sw"] = FIRMWARE_VER;
    dev["cu"] = "http://" + WiFi.localIP().toString();
    serializeJson(d, out);
  }
  mqtt.publish(topic.c_str(), out.c_str(), true);
}
#define HA_STEPS (MAX_OUTPUTS + MAX_GROUPS + 2)

void mqttRestart() { if (mqtt.connected()) { mqtt.publish((mqttBase + "/status").c_str(), "offline", true); mqtt.disconnect(); } mqttTry = mqttWait = 0; }

void mqttLoop(unsigned long now) {
  if (!mqttCfg.on || mqttCfg.host == "" || WiFi.status() != WL_CONNECTED) return;

  if (!mqtt.connected()) {
    if (mqttTry && now - mqttTry < mqttWait) return;
    mqttTry  = now ? now : 1;
    mqttWait = constrain(mqttWait * 2, 5000UL, 300000UL);
    mqttBase = "hydrasprink/" + deviceId();
    mqtt.setServer(mqttCfg.host.c_str(), mqttCfg.port);
    mqtt.setBufferSize(1024);
    mqtt.setSocketTimeout(3);
    mqtt.setCallback(mqttCommand);
    // Open the socket ourselves: 1.5 s limit, so a dead broker can't hold up the web page
    if (!mqttNet.connect(mqttCfg.host.c_str(), mqttCfg.port, 1500)) return;
    String will = mqttBase + "/status";
    if (!mqtt.connect(deviceId().c_str(), mqttCfg.user.length() ? mqttCfg.user.c_str() : nullptr,
                      mqttCfg.pass.length() ? mqttCfg.pass.c_str() : nullptr, will.c_str(), 0, true, "offline")) {
      Serial.printf("[MQTT] Refused, code %d\n", mqtt.state());
      mqttNet.stop();
      return;
    }
    Serial.println("[MQTT] Connected to " + mqttCfg.host);
    mqttWait = 0;
    mqtt.publish(will.c_str(), "online", true);
    mqtt.subscribe((mqttBase + "/zone/+/set").c_str());
    mqtt.subscribe((mqttBase + "/group/+/set").c_str());
    mqtt.subscribe((mqttBase + "/stopall/set").c_str());
    memset(mqttSent, 0xFF, sizeof(mqttSent));
    mqttRain = 0xFF; haStep = 0; haRev = cfgRev;
  }

  mqtt.loop();
  for (int z = 0, n = 0; z < hw.count && n < 4; z++) {
    if (!isZone(z) || mqttSent[z] == (uint8_t)zones[z].active) continue;
    mqttSent[z] = zones[z].active; n++;
    mqtt.publish((mqttBase + "/zone/" + String(z+1) + "/state").c_str(), zones[z].active ? "ON" : "OFF", true);
  }
  if (mqttRain != (uint8_t)rainActive()) {
    mqttRain = rainActive();
    mqtt.publish((mqttBase + "/rain/state").c_str(), mqttRain ? "ON" : "OFF", true);
  }
  if (haRev != cfgRev) { haRev = cfgRev; haStep = 0; }        // a name or group changed
  if (mqttCfg.ha && haStep < HA_STEPS) haAnnounce(haStep++);  // one per pass keeps the loop quick
}
#else
const char* mqttState() { return "not in this build"; }
void mqttRestart() {}
void mqttLoop(unsigned long) {}
#endif
