/*
  ESP32 Mobile OS  v1.0
  ---------------------------------------------------------------
  A phone-style operating system for the ESP32 Dev Module.
  The ESP32 hosts the whole interface (lock screen, home screen,
  apps) and you use it from any browser over Wi-Fi.

  Apps: Monitor, GPIO, Terminal, Files, Notes, Torch, Clock,
        Calculator, OTA Update, Settings

  Board : ESP32 Dev Module (Arduino core 2.x or 3.x)
  Libs  : none (only libraries bundled with the ESP32 core)
  First boot: join Wi-Fi "ESP32-OS" (password esp32os123),
              open http://192.168.4.1, PIN 1234, Settings -> Scan.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <LittleFS.h>
#include <Update.h>
#include <time.h>
#include "index_html.h"

// ---------------- configuration ----------------
#define HOSTNAME        "esp32os"
#define AP_SSID         "ESP32-OS"
#define AP_PASS         "esp32os123"      // min 8 chars
#define DEFAULT_PIN     "1234"
#define GMT_OFFSET_SEC  19800             // India (UTC+5:30). Change for your zone.
#define DST_OFFSET_SEC  0
#define STA_TIMEOUT_MS  15000

WebServer   server(80);
Preferences prefs;

String staSsid, staPass, osPin;
String tokens[4];
uint8_t tokIdx = 0;
uint8_t failCount = 0;
unsigned long lockUntil = 0;
unsigned long lastRetry = 0;
bool otaOk = false;

// ---------------- GPIO bookkeeping ----------------
// Flash pins (6-11) and strapping pins (0, 12) are intentionally excluded.
const uint8_t OUT_PINS[] = {2, 4, 5, 13, 14, 15, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33};
const uint8_t IN_PINS[]  = {34, 35, 36, 39};
enum { PM_NONE = 0, PM_IN, PM_OUT, PM_PWM };
uint8_t pmode[40];
int     pval[40];
int8_t  pchan[40];
int8_t  nextChan = 0;

bool pinAllowed(int p) {
  for (uint8_t q : OUT_PINS) if (q == p) return true;
  for (uint8_t q : IN_PINS)  if (q == p) return true;
  return false;
}
bool inputOnly(int p) {
  for (uint8_t q : IN_PINS) if (q == p) return true;
  return false;
}

void pwmStop(int p) {
  if (pmode[p] != PM_PWM) return;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcDetach(p);
#else
  ledcDetachPin(p);
#endif
}
void pwmStart(int p) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(p, 5000, 8);
#else
  if (pchan[p] < 0) { pchan[p] = nextChan; nextChan = (nextChan + 1) % 16; }
  ledcSetup(pchan[p], 5000, 8);
  ledcAttachPin(p, pchan[p]);
#endif
}
void pwmWrite(int p, int v) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(p, v);
#else
  ledcWrite(pchan[p], v);
#endif
}

bool setPin(int p, const String &m, int v) {
  if (!pinAllowed(p)) return false;
  if (m == "in") {
    pwmStop(p); pinMode(p, INPUT); pmode[p] = PM_IN; pval[p] = 0; return true;
  }
  if (inputOnly(p)) return false;
  if (m == "out") {
    pwmStop(p); pinMode(p, OUTPUT); digitalWrite(p, v ? HIGH : LOW);
    pmode[p] = PM_OUT; pval[p] = v ? 1 : 0; return true;
  }
  if (m == "pwm") {
    v = constrain(v, 0, 255);
    if (pmode[p] != PM_PWM) { pinMode(p, OUTPUT); pwmStart(p); }
    pmode[p] = PM_PWM; pwmWrite(p, v); pval[p] = v; return true;
  }
  return false;
}

// ---------------- helpers ----------------
String jesc(const String &s) {
  String o;
  for (unsigned i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if (c == '\n') o += "\\n";
    else if (c >= 32) o += c;
  }
  return o;
}

String timeStr(const char *fmt) {
  struct tm ti;
  if (!getLocalTime(&ti, 0)) return "";
  char b[40];
  strftime(b, sizeof b, fmt, &ti);
  return String(b);
}

String nthWord(const String &s, int n) {
  int idx = 0, i = 0, len = s.length();
  while (i < len) {
    while (i < len && s[i] == ' ') i++;
    int st = i;
    while (i < len && s[i] != ' ') i++;
    if (i > st) { if (idx == n) return s.substring(st, i); idx++; }
  }
  return "";
}

bool safePath(const String &p) {
  return p.length() > 1 && p.length() <= 32 && p[0] == '/' && p.indexOf("..") < 0;
}

bool authed() {
  String t = server.header("X-Auth");
  if (t.length() < 8) return false;
  for (int i = 0; i < 4; i++) if (tokens[i] == t) return true;
  return false;
}
#define NEED_AUTH if (!authed()) { server.send(401, "application/json", "{\"err\":\"auth\"}"); return; }

String ipStr() {
  if (WiFi.status() == WL_CONNECTED) return WiFi.localIP().toString();
  return WiFi.softAPIP().toString();
}

// ---------------- JSON builders ----------------
String sysJson() {
  bool sta = WiFi.status() == WL_CONNECTED;
  String s = "{";
  s += "\"chip\":\"" + String(ESP.getChipModel()) + "\",";
  s += "\"rev\":" + String(ESP.getChipRevision()) + ",";
  s += "\"cores\":" + String(ESP.getChipCores()) + ",";
  s += "\"mhz\":" + String(ESP.getCpuFreqMHz()) + ",";
  s += "\"heap\":" + String(ESP.getFreeHeap()) + ",";
  s += "\"heapTotal\":" + String(ESP.getHeapSize()) + ",";
  s += "\"flash\":" + String(ESP.getFlashChipSize()) + ",";
  s += "\"sketch\":" + String(ESP.getSketchSize()) + ",";
  s += "\"fsUsed\":" + String((unsigned long)LittleFS.usedBytes()) + ",";
  s += "\"fsTotal\":" + String((unsigned long)LittleFS.totalBytes()) + ",";
  s += "\"up\":" + String((unsigned long)(millis() / 1000)) + ",";
  s += "\"temp\":" + String(temperatureRead(), 1) + ",";
  s += "\"ssid\":\"" + jesc(sta ? WiFi.SSID() : String("")) + "\",";
  s += "\"rssi\":" + String(sta ? WiFi.RSSI() : 0) + ",";
  s += "\"ip\":\"" + ipStr() + "\",";
  s += "\"mac\":\"" + WiFi.macAddress() + "\",";
  s += "\"t\":\"" + timeStr("%H:%M") + "\",";
  s += "\"d\":\"" + timeStr("%a, %d %b %Y") + "\"}";
  return s;
}

String gpioJson() {
  String s = "[";
  bool first = true;
  auto add = [&](int p) {
    if (!first) s += ",";
    first = false;
    const char *m = pmode[p] == PM_IN ? "in" : pmode[p] == PM_OUT ? "out" : pmode[p] == PM_PWM ? "pwm" : "-";
    int v = (pmode[p] == PM_IN) ? digitalRead(p) : pval[p];
    s += "{\"p\":" + String(p) + ",\"m\":\"" + m + "\",\"v\":" + String(v) + ",\"i\":" + (inputOnly(p) ? "1" : "0") + "}";
  };
  for (uint8_t p : OUT_PINS) add(p);
  for (uint8_t p : IN_PINS)  add(p);
  s += "]";
  return s;
}

// ---------------- terminal ----------------
String runCmd(String line) {
  line.trim();
  String c = nthWord(line, 0);
  c.toLowerCase();
  if (c == "help")
    return "help info free uptime ip time scan\n"
           "gpio <pin> <0|1|in|read>\n"
           "pwm <pin> <0-255>\n"
           "ls | cat <file> | rm <file>\n"
           "echo <text> | reboot";
  if (c == "info")
    return String(ESP.getChipModel()) + " rev " + ESP.getChipRevision() + ", " + ESP.getChipCores() +
           " cores @ " + ESP.getCpuFreqMHz() + " MHz\nSDK " + ESP.getSdkVersion() + "\nMAC " + WiFi.macAddress();
  if (c == "free")   return "Heap free " + String(ESP.getFreeHeap()) + " / " + String(ESP.getHeapSize()) + " bytes";
  if (c == "uptime") return String((unsigned long)(millis() / 1000)) + " s";
  if (c == "ip")     return ipStr();
  if (c == "time") {
    String t = timeStr("%Y-%m-%d %H:%M:%S");
    return t.length() ? t : "NTP not synced yet";
  }
  if (c == "scan") {
    int n = WiFi.scanNetworks();
    String o;
    for (int i = 0; i < n; i++) o += WiFi.SSID(i) + "  " + String(WiFi.RSSI(i)) + " dBm\n";
    WiFi.scanDelete();
    return o.length() ? o : "none found";
  }
  if (c == "gpio") {
    int p = nthWord(line, 1).toInt();
    String a = nthWord(line, 2);
    if (!pinAllowed(p)) return "pin not allowed";
    if (a == "in" || a == "read") {
      if (pmode[p] != PM_IN) setPin(p, "in", 0);
      return "GPIO" + String(p) + " = " + String(digitalRead(p));
    }
    if (a == "0" || a == "1") return setPin(p, "out", a.toInt()) ? "ok" : "failed (input-only pin?)";
    return "usage: gpio <pin> <0|1|in|read>";
  }
  if (c == "pwm") {
    int p = nthWord(line, 1).toInt();
    return setPin(p, "pwm", nthWord(line, 2).toInt()) ? "ok" : "failed";
  }
  if (c == "ls") {
    File root = LittleFS.open("/");
    String o;
    File f = root.openNextFile();
    while (f) {
      if (!f.isDirectory()) o += String(f.name()) + "  " + String((unsigned)f.size()) + " B\n";
      f = root.openNextFile();
    }
    return o.length() ? o : "(empty)";
  }
  if (c == "cat") {
    String p = nthWord(line, 1);
    if (!p.startsWith("/")) p = "/" + p;
    if (!safePath(p) || !LittleFS.exists(p)) return "no such file";
    File f = LittleFS.open(p, "r");
    String o;
    while (f.available() && o.length() < 1500) o += (char)f.read();
    return o;
  }
  if (c == "rm") {
    String p = nthWord(line, 1);
    if (!p.startsWith("/")) p = "/" + p;
    return (safePath(p) && LittleFS.remove(p)) ? "removed" : "failed";
  }
  if (c == "echo")   return line.substring(4);
  if (c == "reboot") { server.client().setNoDelay(true); delay(200); ESP.restart(); return "rebooting"; }
  if (c == "") return "";
  return "unknown command: " + c + " (try help)";
}

// ---------------- HTTP handlers ----------------
void hRoot() { server.send_P(200, "text/html", INDEX_HTML); }

void hLogin() {
  if (millis() < lockUntil) {
    server.send(429, "application/json", "{\"wait\":" + String((unsigned long)((lockUntil - millis()) / 1000 + 1)) + "}");
    return;
  }
  if (server.arg("pin") == osPin) {
    failCount = 0;
    String t;
    for (int i = 0; i < 4; i++) { char b[9]; snprintf(b, sizeof b, "%08x", (unsigned)esp_random()); t += b; }
    tokens[tokIdx] = t;
    tokIdx = (tokIdx + 1) % 4;
    server.send(200, "application/json", "{\"tok\":\"" + t + "\"}");
  } else {
    if (++failCount >= 5) { failCount = 0; lockUntil = millis() + 30000UL; }
    server.send(403, "application/json", "{\"err\":\"pin\"}");
  }
}

void hSys()  { NEED_AUTH server.send(200, "application/json", sysJson()); }

void hGpio() {
  NEED_AUTH
  if (server.method() == HTTP_POST) {
    bool ok = setPin(server.arg("p").toInt(), server.arg("m"), server.arg("v").toInt());
    if (!ok) { server.send(400, "application/json", "{\"err\":\"bad pin or mode\"}"); return; }
  }
  server.send(200, "application/json", gpioJson());
}

void hScan() {
  NEED_AUTH
  int n = WiFi.scanNetworks();
  String s = "[";
  for (int i = 0; i < n; i++) {
    if (i) s += ",";
    s += "{\"s\":\"" + jesc(WiFi.SSID(i)) + "\",\"r\":" + String(WiFi.RSSI(i)) + ",\"e\":" +
         (WiFi.encryptionType(i) != WIFI_AUTH_OPEN ? "1" : "0") + "}";
  }
  s += "]";
  WiFi.scanDelete();
  server.send(200, "application/json", s);
}

void hWifi() {
  NEED_AUTH
  String ssid = server.arg("ssid");
  if (ssid.length() == 0) { server.send(400, "application/json", "{\"err\":\"ssid\"}"); return; }
  prefs.putString("ssid", ssid);
  prefs.putString("pass", server.arg("pass"));
  server.send(200, "application/json", "{\"ok\":true}");
  delay(400);
  ESP.restart();
}

void hPin() {
  NEED_AUTH
  String p = server.arg("pin");
  if (p.length() < 4 || p.length() > 8) { server.send(400, "application/json", "{\"err\":\"len\"}"); return; }
  osPin = p;
  prefs.putString("pin", p);
  for (int i = 0; i < 4; i++) tokens[i] = "";   // sign everyone out
  server.send(200, "application/json", "{\"ok\":true}");
}

void hReboot() {
  NEED_AUTH
  server.send(200, "application/json", "{\"ok\":true}");
  delay(400);
  ESP.restart();
}

void hTerm() { NEED_AUTH server.send(200, "text/plain", runCmd(server.arg("c"))); }

void hFsList() {
  NEED_AUTH
  File root = LittleFS.open("/");
  String s = "[";
  bool first = true;
  File f = root.openNextFile();
  while (f) {
    if (!f.isDirectory()) {
      if (!first) s += ",";
      first = false;
      String n = f.name();
      if (!n.startsWith("/")) n = "/" + n;
      s += "{\"n\":\"" + jesc(n) + "\",\"z\":" + String((unsigned)f.size()) + "}";
    }
    f = root.openNextFile();
  }
  s += "]";
  server.send(200, "application/json", s);
}

void hFsRead() {
  NEED_AUTH
  String p = server.arg("path");
  if (!safePath(p) || !LittleFS.exists(p)) { server.send(404, "text/plain", "not found"); return; }
  File f = LittleFS.open(p, "r");
  server.streamFile(f, "text/plain");
  f.close();
}

void hFsWrite() {
  NEED_AUTH
  String p = server.arg("path");
  if (!safePath(p)) { server.send(400, "application/json", "{\"err\":\"path\"}"); return; }
  File f = LittleFS.open(p, "w");
  if (!f) { server.send(500, "application/json", "{\"err\":\"open\"}"); return; }
  f.print(server.arg("data"));
  f.close();
  server.send(200, "application/json", "{\"ok\":true}");
}

void hFsDel() {
  NEED_AUTH
  String p = server.arg("path");
  bool ok = safePath(p) && LittleFS.remove(p);
  server.send(ok ? 200 : 404, "application/json", ok ? "{\"ok\":true}" : "{\"err\":\"nofile\"}");
}

// OTA firmware upload
void hUpdateDone() {
  NEED_AUTH
  bool ok = otaOk && !Update.hasError();
  server.send(200, "application/json", ok ? "{\"ok\":true}" : "{\"ok\":false}");
  if (ok) { delay(500); ESP.restart(); }
}
void hUpdateUpload() {
  if (!authed()) return;
  HTTPUpload &u = server.upload();
  if (u.status == UPLOAD_FILE_START) {
    otaOk = Update.begin(UPDATE_SIZE_UNKNOWN);
  } else if (u.status == UPLOAD_FILE_WRITE) {
    if (otaOk && Update.write(u.buf, u.currentSize) != u.currentSize) otaOk = false;
  } else if (u.status == UPLOAD_FILE_END) {
    if (otaOk && !Update.end(true)) otaOk = false;
  } else if (u.status == UPLOAD_FILE_ABORTED) {
    Update.abort(); otaOk = false;
  }
}

// ---------------- Wi-Fi ----------------
void startAP() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASS);
}

void connectWifi() {
  WiFi.setHostname(HOSTNAME);
  if (staSsid.length() == 0) { startAP(); return; }
  WiFi.mode(WIFI_STA);
  WiFi.begin(staSsid.c_str(), staPass.c_str());
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < STA_TIMEOUT_MS) delay(250);
  if (WiFi.status() != WL_CONNECTED) startAP();   // fallback hotspot, keeps retrying in loop()
}

// ---------------- setup / loop ----------------
void setup() {
  Serial.begin(115200);
  memset(pmode, 0, sizeof pmode);
  memset(pval, 0, sizeof pval);
  for (int i = 0; i < 40; i++) pchan[i] = -1;

  LittleFS.begin(true);   // formats on first boot
  prefs.begin("os", false);
  staSsid = prefs.getString("ssid", "");
  staPass = prefs.getString("pass", "");
  osPin   = prefs.getString("pin", DEFAULT_PIN);

  connectWifi();
  configTime(GMT_OFFSET_SEC, DST_OFFSET_SEC, "pool.ntp.org", "time.google.com");
  MDNS.begin(HOSTNAME);

  const char *hk[] = {"X-Auth"};
  server.collectHeaders(hk, 1);

  server.on("/", HTTP_GET, hRoot);
  server.on("/api/login", HTTP_POST, hLogin);
  server.on("/api/sys", HTTP_GET, hSys);
  server.on("/api/gpio", HTTP_ANY, hGpio);
  server.on("/api/scan", HTTP_GET, hScan);
  server.on("/api/wifi", HTTP_POST, hWifi);
  server.on("/api/pin", HTTP_POST, hPin);
  server.on("/api/reboot", HTTP_POST, hReboot);
  server.on("/api/term", HTTP_POST, hTerm);
  server.on("/api/fs", HTTP_GET, hFsList);
  server.on("/api/fs/read", HTTP_GET, hFsRead);
  server.on("/api/fs/write", HTTP_POST, hFsWrite);
  server.on("/api/fs/del", HTTP_POST, hFsDel);
  server.on("/api/update", HTTP_POST, hUpdateDone, hUpdateUpload);
  server.onNotFound([]() { server.send(404, "text/plain", "not found"); });
  server.begin();

  Serial.println();
  Serial.println("ESP32 OS ready");
  Serial.println("  http://" HOSTNAME ".local");
  Serial.println("  http://" + ipStr());
}

void loop() {
  server.handleClient();

  // keep trying to join the saved network if we dropped / never connected
  if (staSsid.length() && WiFi.status() != WL_CONNECTED && millis() - lastRetry > 30000UL) {
    lastRetry = millis();
    WiFi.begin(staSsid.c_str(), staPass.c_str());
  }
  delay(1);
}
