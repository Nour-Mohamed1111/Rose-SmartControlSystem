#pragma once
// =====================================================
//  الثوابت والمتغيرات والأدوات المشتركة — متعدلش هنا
// =====================================================

const char* FW_VERSION = "v3.2";

// ---------- الحدود ----------
const int MAX_RELAYS  = 10;
const int MAX_SERVOS  = 4;
const int MAX_BUTTONS = 6;
const int MAX_IR      = 12;
const int MAX_GDEV    = MAX_RELAYS + MAX_SERVOS;   // أجهزة جوجل

// ---------- أرقام الأهداف (الزراير والريموت وجوجل والتايمر) ----------
//   0 .. 9      = ريلاي
//   100 .. 103  = سيرفو (SERVO_BASE + رقمه)
//   -2          = ALL OFF (للريموت بس)
const int SERVO_BASE      = 100;
const int TARGET_ALL      = -2;
const int TARGET_LOCK_OLD = -1;     // رقم القفل في النسخ القديمة، بيتحول لوحده لأول سيرفو
const int TARGET_GONE     = -999;   // جهاز اتمسح

const unsigned long DEBOUNCE_MS     = 50;
const unsigned long STARTUP_BEEP_MS = 500;      // زنة التشغيل
const long MAX_TIMER_SEC            = 604800;   // أقصى تايمر = 7 أيام

// ---------- قنوات الـ PWM ----------
// البازر على قناة 2، فالسيرفوهات على 0 و1 و4 و5 علشان محدش يبوّظ تردد التاني
const int SERVO_CH[MAX_SERVOS] = {0, 1, 4, 5};
const int BUZZER_CHANNEL = 2;
const int BUZZ_FREQ      = 2500;

// ---------- البِنات ----------
const int OUT_PINS[] = {2, 4, 5, 12, 13, 14, 15, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33};
const int OUT_PIN_COUNT = sizeof(OUT_PINS) / sizeof(OUT_PINS[0]);
const int INPUT_ONLY_PINS[] = {34, 35, 36, 39};
const int INPUT_ONLY_COUNT = sizeof(INPUT_ONLY_PINS) / sizeof(INPUT_ONLY_PINS[0]);
const int DEF_RELAY_COUNT = sizeof(CFG_RELAYS) / sizeof(CFG_RELAYS[0]);
// GPIO 12 لو كان HIGH وقت التشغيل الـ ESP32 مش بيقوم، ومستقبل الـ IR طبيعته HIGH
const int NO_IR_PIN = 12;

const int IR_UNKNOWN = (int)UNKNOWN;

#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  #define ROSE_CORE3 1
#else
  #define ROSE_CORE3 0
#endif

// ---------- شكل الإعدادات ----------
struct RelayCfg {
  String name;
  int    pin;
};

struct ServoCfg {
  String name;
  int    pin;
  int    openAngle;   // OPEN = ON  (الباب مفتوح)
  int    lockAngle;   // LOCK = OFF (الباب مقفول)
};

struct ButtonCfg {
  int  pin;
  int  target;     // رقم الهدف (شوف فوق)
  bool latching;   // true = مفتاح ثابت، false = زرار ضاغط
};

struct IrMap {
  int      proto;
  uint16_t addr;
  uint16_t cmd;
  int      target;
};

struct GoogleDev {
  String id;       // Sinric Pro Device ID
  int    target;   // ريلاي = Switch، سيرفو = Lock
};

RelayCfg  relayCfg[MAX_RELAYS];
int       relayCount = 0;
ServoCfg  servoCfg[MAX_SERVOS];
int       servoCount = 0;
ButtonCfg buttonCfg[MAX_BUTTONS];
int       buttonCount = 0;
IrMap     irMap[MAX_IR];
int       irCount = 0;
GoogleDev gDev[MAX_GDEV];
int       gDevCount = 0;

// ---------- إعدادات الجهاز ----------
String devName   = "";
String devHost   = "";
String adminUser = "";
String adminPass = "";
String apPass    = "";
int    irPin     = CFG_IR_PIN;   // بيتغير من صفحة /ir

// ---------- متغيرات التشغيل ----------
bool relayState[MAX_RELAYS];
bool servoOn[MAX_SERVOS];        // true = مفتوح (ON)، false = مقفول (OFF)

// التايمرات (0 = مفيش تايمر). بتتمسح لو الجهاز عمل ريستارت.
unsigned long relayTimerEnd[MAX_RELAYS];
unsigned long servoTimerEnd[MAX_SERVOS];
// الحالة اللي الجهاز هيروح عليها لما التايمر يخلص
bool relayTimerTarget[MAX_RELAYS];
bool servoTimerTarget[MAX_SERVOS];

bool buzzing = false;
unsigned long buzzStart = 0;

bool btnStable[MAX_BUTTONS];
bool btnLastRead[MAX_BUTTONS];
unsigned long btnChangeT[MAX_BUTTONS];

String staSsid = "";
String staPass = "";
bool mdnsStarted = false;
bool wasConnected = false;
unsigned long lastReconnectTry = 0;

String sinricKey = "";
String sinricSecret = "";
bool sinricEnabled = false;
bool cloudConnected = false;
bool needCloudSync = false;

bool otaRunning = false;
bool otaOk = false;
String otaError = "";

bool irLearning = false;
bool irLearned = false;
int  irLearnedCmd = 0;
int  irLearnedAddr = 0;
int  irLearnedProto = 0;

WebServer server(80);
DNSServer dnsServer;
Preferences prefs;

// ---------- إعلان مسبق للدوال اللي بتتنادى قبل ما تتعرّف ----------
void setRelay(int i, bool on, const char* source, bool notifyCloud = true);
void setServo(int k, bool on, const char* source, bool notifyCloud = true);
void cloudRelay(int i);
void cloudServo(int k);

// =====================================================
// ================= أدوات مساعدة ======================
// =====================================================
String jsonStr(const String& s) {
  String o = "\"";
  for (unsigned int i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c >= 0x20) o += c;
  }
  o += "\"";
  return o;
}

String htmlEsc(const String& s) {
  String o = "";
  for (unsigned int i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '<') o += "&lt;";
    else if (c == '>') o += "&gt;";
    else if (c == '&') o += "&amp;";
    else if (c == '"') o += "&quot;";
    else o += c;
  }
  return o;
}

String backLink(const char* path) {
  return String(" <a href='") + path + "'>Back</a>";
}

void sendMessagePage(const String& title, const String& msg) {
  String h = "<!DOCTYPE html><html><head><meta charset='utf-8'>"
             "<meta name='viewport' content='width=device-width,initial-scale=1'>"
             "<link rel='stylesheet' href='/theme.css'><script src='/theme.js'></script>"
             "<title>" + title + "</title></head><body><div class='wrap'>"
             "<h1>" + title + "</h1><div class='box msg'>" + msg + "</div></div></body></html>";
  server.send(200, "text/html; charset=utf-8", h);
}

bool homeConnected() {
  return WiFi.status() == WL_CONNECTED;
}

bool checkAuth() {
  if (server.authenticate(adminUser.c_str(), adminPass.c_str())) return true;
  server.requestAuthentication();
  return false;
}

bool validDeviceId(const String& s) {
  if (s.length() == 0) return true;
  if (s.length() != 24) return false;
  for (unsigned int i = 0; i < s.length(); i++) {
    if (!isxdigit(s[i])) return false;
  }
  return true;
}

bool validHost(const String& h) {
  if (h.length() < 1 || h.length() > 24) return false;
  if (h[0] == '-' || h[h.length() - 1] == '-') return false;
  for (unsigned int i = 0; i < h.length(); i++) {
    char c = h[i];
    bool ok = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-';
    if (!ok) return false;
  }
  return true;
}

// ---------- الأهداف ----------
bool isRelayTarget(int t) { return t >= 0 && t < relayCount; }
bool isServoTarget(int t) { return t >= SERVO_BASE && t < SERVO_BASE + servoCount; }
bool validTarget(int t)   { return isRelayTarget(t) || isServoTarget(t); }

String targetName(int t) {
  if (t == TARGET_ALL) return "ALL OFF";
  if (isRelayTarget(t)) return relayCfg[t].name;
  if (isServoTarget(t)) return servoCfg[t - SERVO_BASE].name;
  return "?";
}

// قايمة الأهداف للصفحات: [{"v":رقم,"n":"اسم","k":"relay|servo|all"}]
String targetsJson(bool withAll) {
  String j = "[";
  bool first = true;
  for (int i = 0; i < relayCount; i++) {
    if (!first) j += ",";
    j += "{\"v\":" + String(i) + ",\"n\":" + jsonStr(relayCfg[i].name) + ",\"k\":\"relay\"}";
    first = false;
  }
  for (int k = 0; k < servoCount; k++) {
    if (!first) j += ",";
    j += "{\"v\":" + String(SERVO_BASE + k) + ",\"n\":" + jsonStr(servoCfg[k].name) + ",\"k\":\"servo\"}";
    first = false;
  }
  if (withAll) {
    if (!first) j += ",";
    j += "{\"v\":" + String(TARGET_ALL) + ",\"n\":\"ALL OFF (turn everything off)\",\"k\":\"all\"}";
  }
  j += "]";
  return j;
}

// ---------- جوجل ----------
int gDevForTarget(int t) {
  for (int i = 0; i < gDevCount; i++) if (gDev[i].target == t) return i;
  return -1;
}

int gDevForId(const String& id) {
  for (int i = 0; i < gDevCount; i++) if (gDev[i].id == id) return i;
  return -1;
}

// ---------- البِنات ----------
bool inOutPins(int p) {
  for (int i = 0; i < OUT_PIN_COUNT; i++) if (OUT_PINS[i] == p) return true;
  return false;
}

bool isInputOnlyPin(int p) {
  for (int i = 0; i < INPUT_ONLY_COUNT; i++) if (INPUT_ONLY_PINS[i] == p) return true;
  return false;
}

// ريلاي أو سيرفو
bool isOutputPinOk(int p) {
  return inOutPins(p) && p != CFG_BUZZER_PIN && p != irPin;
}

bool isButtonPinOk(int p) {
  return (inOutPins(p) || isInputOnlyPin(p)) && p != CFG_BUZZER_PIN && p != irPin;
}

bool isIrPinOk(int p) {
  return (inOutPins(p) || isInputOnlyPin(p)) && p != CFG_BUZZER_PIN && p != NO_IR_PIN;
}

bool pinUsedByDevice(int p) {
  for (int i = 0; i < relayCount; i++)  if (relayCfg[i].pin == p) return true;
  for (int k = 0; k < servoCount; k++)  if (servoCfg[k].pin == p) return true;
  for (int b = 0; b < buttonCount; b++) if (buttonCfg[b].pin == p) return true;
  return false;
}

String pinListJson(bool forButtons) {
  String j = "[";
  bool first = true;
  for (int i = 0; i < OUT_PIN_COUNT; i++) {
    if (!isOutputPinOk(OUT_PINS[i])) continue;
    if (!first) j += ",";
    j += OUT_PINS[i];
    first = false;
  }
  if (forButtons) {
    for (int i = 0; i < INPUT_ONLY_COUNT; i++) {
      if (!isButtonPinOk(INPUT_ONLY_PINS[i])) continue;
      if (!first) j += ",";
      j += INPUT_ONLY_PINS[i];
      first = false;
    }
  }
  j += "]";
  return j;
}

// البِنات المتاحة للـ IR (من غير اللي مستخدمة)
String irPinListJson() {
  String j = "[";
  bool first = true;
  for (int i = 0; i < OUT_PIN_COUNT + INPUT_ONLY_COUNT; i++) {
    int p = (i < OUT_PIN_COUNT) ? OUT_PINS[i] : INPUT_ONLY_PINS[i - OUT_PIN_COUNT];
    if (!isIrPinOk(p)) continue;
    if (p != irPin && pinUsedByDevice(p)) continue;
    if (!first) j += ",";
    j += p;
    first = false;
  }
  j += "]";
  return j;
}