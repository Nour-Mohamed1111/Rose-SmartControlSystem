#pragma once
// =====================================================
//  الـ API وتسجيل الصفحات — متعدلش هنا
// =====================================================

void sendPage(const char* html) {
  server.send(200, "text/html; charset=utf-8", html);
}

// ================= الحالة =================
String stateJson() {
  String j = "{\"relays\":[";
  for (int i = 0; i < relayCount; i++) {
    j += relayState[i] ? "true" : "false";
    if (i < relayCount - 1) j += ",";
  }
  j += "],\"names\":[";
  for (int i = 0; i < relayCount; i++) {
    j += jsonStr(relayCfg[i].name);
    if (i < relayCount - 1) j += ",";
  }
  j += "],\"timers\":[";
  for (int i = 0; i < relayCount; i++) {
    j += String(timerLeft(relayTimerEnd[i]));
    if (i < relayCount - 1) j += ",";
  }
  j += "],\"tt\":[";
  for (int i = 0; i < relayCount; i++) {
    j += relayTimerTarget[i] ? "true" : "false";
    if (i < relayCount - 1) j += ",";
  }
  j += "],\"servos\":[";
  for (int k = 0; k < servoCount; k++) {
    j += "{\"n\":" + jsonStr(servoCfg[k].name);
    j += ",\"on\":" + String(servoOn[k] ? "true" : "false");
    j += ",\"t\":" + String(timerLeft(servoTimerEnd[k]));
    j += ",\"a\":" + String(servoAngle(k));
    j += ",\"tt\":" + String(servoTimerTarget[k] ? "true" : "false") + "}";
    if (k < servoCount - 1) j += ",";
  }
  j += "],\"sb\":";
  j += SERVO_BASE;
  j += ",\"dev\":";
  j += jsonStr(devName);
  j += ",\"host\":";
  j += jsonStr(devHost);
  j += ",\"ip\":";
  j += jsonStr(homeConnected() ? WiFi.localIP().toString() : String(""));
  j += ",\"cloud\":";
  j += cloudConnected ? "true" : "false";
  j += ",\"fw\":";
  j += jsonStr(FW_VERSION);
  j += "}";
  return j;
}

void sendState() {
  server.send(200, "application/json", stateJson());
}

// ================= الثيم =================
void handleThemeCss() {
  server.sendHeader("Cache-Control", "max-age=600");
  server.send(200, "text/css", THEME_CSS);
}

void handleThemeJs() {
  server.sendHeader("Cache-Control", "max-age=600");
  server.send(200, "application/javascript", THEME_JS);
}

// ================= التحكم =================
void handleRoot() {
  sendPage(INDEX_HTML);
}

void handleRelay() {
  if (!server.hasArg("id")) { server.send(400, "text/plain", "bad id"); return; }
  int id = server.arg("id").toInt();
  if (id < 0 || id >= relayCount) { server.send(400, "text/plain", "bad id"); return; }
  String st = server.arg("state");
  bool newState = (st == "toggle") ? !relayState[id] : (st == "1" || st == "on");
  setRelay(id, newState, "WEB");
  sendState();
}

// /api/servo?id=0&state=open|lock|toggle
void handleServo() {
  if (!server.hasArg("id")) { server.send(400, "text/plain", "bad id"); return; }
  int k = server.arg("id").toInt();
  if (k < 0 || k >= servoCount) { server.send(400, "text/plain", "This servo does not exist"); return; }
  String st = server.arg("state");
  if (st == "open")        setServo(k, true, "WEB");
  else if (st == "lock")   setServo(k, false, "WEB");
  else if (st == "toggle") setServo(k, !servoOn[k], "WEB");
  sendState();
}

// /api/servo/test?id=0&angle=30  (من /hardware: بيحرك بس، من غير حفظ)
void handleServoTest() {
  if (!checkAuth()) return;
  if (!server.hasArg("id") || !server.hasArg("angle")) { server.send(400, "text/plain", "bad args"); return; }
  int k = server.arg("id").toInt();
  int a = server.arg("angle").toInt();
  if (k < 0 || k >= servoCount) { server.send(400, "text/plain", "Save the servo first, then Try."); return; }
  if (a < 0 || a > 180) { server.send(400, "text/plain", "Angle must be 0 - 180"); return; }
  servoWriteRaw(k, a);
  Serial.printf("SERVO TEST %s -> %d deg\n", servoCfg[k].name.c_str(), a);
  server.send(200, "text/plain", "OK");
}

void handleAll() {
  allOff("WEB");
  sendState();
}

// /api/timer?id=رقم الهدف&sec=الثواني (0 = إلغاء)
void handleTimer() {
  if (!server.hasArg("id") || !server.hasArg("sec")) { server.send(400, "text/plain", "bad args"); return; }
  int  t    = server.arg("id").toInt();
  long secs = server.arg("sec").toInt();
  if (secs < 0 || secs > MAX_TIMER_SEC) { server.send(400, "text/plain", "Timer: from 1 second up to 7 days"); return; }
  if (!startTimer(t, secs)) { server.send(400, "text/plain", "bad id"); return; }
  Serial.printf("TIMER %s: %ld s\n", targetName(t).c_str(), secs);
  sendState();
}

// ================= الواي فاي =================
void handleWifiPage() {
  if (!checkAuth()) return;
  sendPage(WIFI_HTML);
}

void handleWifiInfo() {
  if (!checkAuth()) return;
  String j = "{\"ssid\":";
  j += jsonStr(staSsid);
  j += ",\"connected\":";
  j += homeConnected() ? "true" : "false";
  j += ",\"ip\":";
  j += jsonStr(homeConnected() ? WiFi.localIP().toString() : String(""));
  j += ",\"rssi\":";
  j += homeConnected() ? WiFi.RSSI() : 0;
  j += ",\"cloudSet\":";
  j += sinricConfigured() ? "true" : "false";
  j += ",\"cloud\":";
  j += cloudConnected ? "true" : "false";
  j += ",\"relays\":";
  j += relayCount;
  j += ",\"servos\":";
  j += servoCount;
  j += ",\"buttons\":";
  j += buttonCount;
  j += ",\"irPin\":";
  j += irPin;
  j += ",\"irCount\":";
  j += irCount;
  j += ",\"dev\":";
  j += jsonStr(devName);
  j += ",\"host\":";
  j += jsonStr(devHost);
  j += ",\"fw\":";
  j += jsonStr(FW_VERSION);
  j += "}";
  server.send(200, "application/json", j);
}

void handleScan() {
  if (!checkAuth()) return;
  int n = WiFi.scanNetworks();
  String j = "[";
  bool first = true;
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i);
    if (s.length() == 0) continue;
    if (!first) j += ",";
    j += "{\"s\":" + jsonStr(s) + ",\"r\":" + String(WiFi.RSSI(i)) + "}";
    first = false;
  }
  j += "]";
  WiFi.scanDelete();
  server.send(200, "application/json", j);
}

void handleWifiSave() {
  if (!checkAuth()) return;
  String s = server.arg("ssid");
  String p = server.arg("pass");
  s.trim();
  if (s.length() == 0) {
    sendMessagePage("Error", "Network name is empty." + backLink("/wifi"));
    return;
  }
  prefs.putString("ssid", s);
  prefs.putString("pass", p);
  Serial.println("Home WiFi saved: " + s + "  -> restarting");
  sendMessagePage("Saved &#9989;",
    "Restarting now...<br><br>"
    "1. Connect your phone to your home WiFi.<br>"
    "2. Open <b>http://" + htmlEsc(devHost) + ".local</b><br>"
    "or check the IP in the Serial Monitor.<br><br>"
    "If it fails, connect to <b>" + htmlEsc(devName) + "</b> and open <b>192.168.4.1/wifi</b>");
  delay(1500);
  ESP.restart();
}

void handleWifiForget() {
  if (!checkAuth()) return;
  prefs.remove("ssid");
  prefs.remove("pass");
  Serial.println("Home WiFi forgotten -> restarting");
  sendMessagePage("Forgotten",
    "Home router removed. Restarting...<br>Connect to <b>" + htmlEsc(devName) + "</b> and open <b>192.168.4.1</b>");
  delay(1500);
  ESP.restart();
}

// ================= الاسم والباسوردات =================
void handleDevicePage() {
  if (!checkAuth()) return;
  sendPage(DEVICE_HTML);
}

void handleDeviceInfo() {
  if (!checkAuth()) return;
  String j = "{\"name\":";
  j += jsonStr(devName);
  j += ",\"host\":";
  j += jsonStr(devHost);
  j += ",\"user\":";
  j += jsonStr(adminUser);
  j += "}";
  server.send(200, "application/json", j);
}

void handleDeviceSave() {
  if (!checkAuth()) return;
  String back = backLink("/device");

  String n = server.arg("name"); n.trim();
  String h = server.arg("host"); h.trim(); h.toLowerCase();
  String u = server.arg("user"); u.trim();
  String p = server.arg("pass");
  String a = server.arg("ap");

  if (n.length() == 0 || n.length() > 24) { sendMessagePage("Error", "Device name must be 1 to 24 characters." + back); return; }
  if (!validHost(h)) { sendMessagePage("Error", "Web address: small English letters, numbers and - only." + back); return; }
  if (u.length() == 0 || u.length() > 20) { sendMessagePage("Error", "Username must be 1 to 20 characters." + back); return; }
  if (p.length() > 0 && p.length() < 4) { sendMessagePage("Error", "Admin password: at least 4 characters." + back); return; }
  if (a.length() > 0 && (a.length() < 8 || a.length() > 63)) { sendMessagePage("Error", "Backup WiFi password: 8 to 63 characters." + back); return; }

  prefs.putString("dname", n);
  prefs.putString("dhost", h);
  prefs.putString("auser", u);
  if (p.length() > 0) prefs.putString("apass", p);
  if (a.length() > 0) prefs.putString("appw", a);

  Serial.println("Device settings saved -> restarting");
  sendMessagePage("Saved &#9989;",
    "Restarting now... wait 5 seconds then open <b>http://" + htmlEsc(h) + ".local</b><br><br>"
    "Backup WiFi name is now <b>" + htmlEsc(n) + "</b>.<br>"
    "If you changed the admin login, the browser will ask for it again.");
  delay(1500);
  ESP.restart();
}

void handleDeviceReset() {
  if (!checkAuth()) return;
  prefs.clear();
  Serial.println("FACTORY RESET -> restarting");
  sendMessagePage("Factory reset",
    "Everything was erased. Restarting...<br><br>"
    "Connect to <b>" + htmlEsc(String(CFG_DEVICE_NAME)) + "</b> and open <b>192.168.4.1</b>");
  delay(1500);
  ESP.restart();
}

// ================= الريلايات والسيرفوهات والزراير =================
void handleHwPage() {
  if (!checkAuth()) return;
  sendPage(HW_HTML);
}

void handleHwInfo() {
  if (!checkAuth()) return;
  String j = "{\"relays\":[";
  for (int i = 0; i < relayCount; i++) {
    j += "{\"name\":" + jsonStr(relayCfg[i].name);
    j += ",\"pin\":" + String(relayCfg[i].pin) + "}";
    if (i < relayCount - 1) j += ",";
  }
  j += "],\"servos\":[";
  for (int k = 0; k < servoCount; k++) {
    j += "{\"name\":" + jsonStr(servoCfg[k].name);
    j += ",\"pin\":" + String(servoCfg[k].pin);
    j += ",\"open\":" + String(servoCfg[k].openAngle);
    j += ",\"lock\":" + String(servoCfg[k].lockAngle) + "}";
    if (k < servoCount - 1) j += ",";
  }
  j += "],\"buttons\":[";
  for (int i = 0; i < buttonCount; i++) {
    j += "{\"pin\":" + String(buttonCfg[i].pin);
    j += ",\"target\":" + String(buttonCfg[i].target);
    j += ",\"latching\":" + String(buttonCfg[i].latching ? "true" : "false") + "}";
    if (i < buttonCount - 1) j += ",";
  }
  j += "],\"sb\":";
  j += SERVO_BASE;
  j += ",\"rpins\":";
  j += pinListJson(false);
  j += ",\"bpins\":";
  j += pinListJson(true);
  j += "}";
  server.send(200, "application/json", j);
}

void handleHwSave() {
  if (!checkAuth()) return;
  String back = backLink("/hardware");

  int rc = server.arg("rcount").toInt();
  int sc = server.arg("scount").toInt();
  int bc = server.arg("bcount").toInt();
  if (rc < 1 || rc > MAX_RELAYS)  { sendMessagePage("Error", "Wrong relay count." + back); return; }
  if (sc < 0 || sc > MAX_SERVOS)  { sendMessagePage("Error", "Wrong servo count." + back); return; }
  if (bc < 0 || bc > MAX_BUTTONS) { sendMessagePage("Error", "Wrong button count." + back); return; }

  int used[MAX_RELAYS + MAX_SERVOS + MAX_BUTTONS];
  int usedN = 0;
  auto taken = [&](int p) -> bool {
    for (int i = 0; i < usedN; i++) if (used[i] == p) return true;
    return false;
  };

  // ---------- الريلايات ----------
  RelayCfg tmpR[MAX_RELAYS];
  int relayFrom[MAX_RELAYS];   // رقمه قبل الحفظ (-1 = جديد)
  for (int i = 0; i < rc; i++) {
    String n = server.arg("rn" + String(i)); n.trim();
    int p = server.arg("rp" + String(i)).toInt();
    int o = server.hasArg("ro" + String(i)) ? server.arg("ro" + String(i)).toInt() : -1;
    if (n.length() == 0) n = "Relay " + String(i + 1);
    if (n.length() > 20) n = n.substring(0, 20);
    if (!isOutputPinOk(p)) { sendMessagePage("Error", "GPIO " + String(p) + " is not allowed for <b>" + htmlEsc(n) + "</b>." + back); return; }
    if (taken(p))          { sendMessagePage("Error", "GPIO " + String(p) + " is used twice." + back); return; }
    used[usedN++] = p;
    tmpR[i].name = n;
    tmpR[i].pin = p;
    relayFrom[i] = (o >= 0 && o < relayCount) ? o : -1;
  }

  // ---------- السيرفوهات ----------
  ServoCfg tmpS[MAX_SERVOS];
  int servoFrom[MAX_SERVOS];
  for (int i = 0; i < sc; i++) {
    String n = server.arg("sn" + String(i)); n.trim();
    int p = server.arg("sp" + String(i)).toInt();
    String sa = server.arg("sa" + String(i)); sa.trim();
    String sb = server.arg("sb" + String(i)); sb.trim();
    int o = server.hasArg("so" + String(i)) ? server.arg("so" + String(i)).toInt() : -1;
    int a = sa.toInt();
    int b = sb.toInt();
    if (n.length() == 0) n = "Servo " + String(i + 1);
    if (n.length() > 20) n = n.substring(0, 20);
    if (!isOutputPinOk(p)) { sendMessagePage("Error", "GPIO " + String(p) + " is not allowed for <b>" + htmlEsc(n) + "</b>." + back); return; }
    if (taken(p))          { sendMessagePage("Error", "GPIO " + String(p) + " is used twice." + back); return; }
    if (sa.length() == 0 || sb.length() == 0 || a < 0 || a > 180 || b < 0 || b > 180) {
      sendMessagePage("Error", "Angles for <b>" + htmlEsc(n) + "</b> must be 0 - 180." + back);
      return;
    }
    used[usedN++] = p;
    tmpS[i].name = n;
    tmpS[i].pin = p;
    tmpS[i].openAngle = a;
    tmpS[i].lockAngle = b;
    servoFrom[i] = (o >= 0 && o < servoCount) ? o : -1;
  }

  // ---------- الزراير ----------
  ButtonCfg tmpB[MAX_BUTTONS];
  for (int i = 0; i < bc; i++) {
    int  p = server.arg("bp" + String(i)).toInt();
    int  t = server.arg("bt" + String(i)).toInt();
    bool l = server.arg("bl" + String(i)) == "1";
    if (!isButtonPinOk(p)) { sendMessagePage("Error", "GPIO " + String(p) + " is not allowed for a button." + back); return; }
    if (taken(p))          { sendMessagePage("Error", "GPIO " + String(p) + " is used twice." + back); return; }
    used[usedN++] = p;
    bool okT = (t >= 0 && t < rc) || (t >= SERVO_BASE && t < SERVO_BASE + sc);
    if (!okT) { sendMessagePage("Error", "Button " + String(i + 1) + " points to something that does not exist." + back); return; }
    tmpB[i].pin = p;
    tmpB[i].target = t;
    tmpB[i].latching = l;
  }

  // ---------- الريموت وجوجل يفضلوا مربوطين صح ----------
  int relayTo[MAX_RELAYS];
  int servoTo[MAX_SERVOS];
  for (int i = 0; i < MAX_RELAYS; i++) relayTo[i] = TARGET_GONE;
  for (int k = 0; k < MAX_SERVOS; k++) servoTo[k] = TARGET_GONE;
  for (int i = 0; i < rc; i++) if (relayFrom[i] >= 0) relayTo[relayFrom[i]] = i;
  for (int k = 0; k < sc; k++) if (servoFrom[k] >= 0) servoTo[servoFrom[k]] = SERVO_BASE + k;
  auto remap = [&](int t) -> int {
    if (t == TARGET_ALL) return t;
    if (t >= 0 && t < MAX_RELAYS) return relayTo[t];
    if (t >= SERVO_BASE && t < SERVO_BASE + MAX_SERVOS) return servoTo[t - SERVO_BASE];
    return TARGET_GONE;
  };

  bool newOn[MAX_SERVOS];
  for (int k = 0; k < sc; k++) newOn[k] = (servoFrom[k] >= 0) ? servoOn[servoFrom[k]] : false;

  int n = 0;
  for (int i = 0; i < irCount; i++) {
    int t = remap(irMap[i].target);
    if (t == TARGET_GONE) continue;
    irMap[n] = irMap[i];
    irMap[n].target = t;
    n++;
  }
  irCount = n;

  n = 0;
  for (int i = 0; i < gDevCount; i++) {
    int t = remap(gDev[i].target);
    if (t == TARGET_GONE || t == TARGET_ALL) continue;
    gDev[n] = gDev[i];
    gDev[n].target = t;
    n++;
  }
  gDevCount = n;

  // ---------- الحفظ ----------
  relayCount = rc;
  servoCount = sc;
  buttonCount = bc;
  for (int i = 0; i < rc; i++) relayCfg[i] = tmpR[i];
  for (int k = 0; k < sc; k++) servoCfg[k] = tmpS[k];
  for (int i = 0; i < bc; i++) buttonCfg[i] = tmpB[i];

  char key[8];
  for (int i = 0; i < MAX_RELAYS; i++) {   // كل الريلايات تبدأ مقفولة بعد التغيير
    relayState[i] = false;
    relayTimerEnd[i] = 0;
    sprintf(key, "r%d", i);
    prefs.remove(key);
  }
  for (int k = 0; k < MAX_SERVOS; k++) {
    servoTimerEnd[k] = 0;
    servoOn[k] = (k < sc) ? newOn[k] : false;
    if (k >= sc) {
      sprintf(key, "ss%d", k);
      prefs.remove(key);
    }
  }
  saveConfig();
  saveState();

  Serial.println("Hardware config saved -> restarting");
  sendMessagePage("Saved &#9989;",
    "Restarting with the new setup...<br><br>"
    "All relays are OFF. Open <b>http://" + htmlEsc(devHost) + ".local</b> in 5 seconds.");
  delay(1500);
  ESP.restart();
}

// ================= الـ IR =================
void handleIrPage() {
  if (!checkAuth()) return;
  sendPage(IR_HTML);
}

void handleIrInfo() {
  if (!checkAuth()) return;
  String j = "{\"pin\":";
  j += irPin;
  j += ",\"pins\":";
  j += irPinListJson();
  j += ",\"learning\":";
  j += irLearning ? "true" : "false";
  j += ",\"learned\":";
  j += irLearned ? "true" : "false";
  j += ",\"cmd\":";
  j += irLearnedCmd;
  j += ",\"addr\":";
  j += irLearnedAddr;
  j += ",\"proto\":";
  j += irLearnedProto;
  j += ",\"targets\":";
  j += targetsJson(true);
  j += ",\"maps\":[";
  for (int i = 0; i < irCount; i++) {
    j += "{\"id\":" + String(i);
    j += ",\"cmd\":" + String(irMap[i].cmd);
    j += ",\"addr\":" + String(irMap[i].addr);
    j += ",\"proto\":" + String(irMap[i].proto);
    j += ",\"name\":" + jsonStr(targetName(irMap[i].target)) + "}";
    if (i < irCount - 1) j += ",";
  }
  j += "]}";
  server.send(200, "application/json", j);
}

void handleIrLearn() {
  if (!checkAuth()) return;
  irLearning = true;
  irLearned = false;
  Serial.println("IR: listening...");
  server.send(200, "text/plain", "OK");
}

void handleIrAdd() {
  if (!checkAuth()) return;
  int proto  = server.arg("proto").toInt();
  int addr   = server.arg("addr").toInt();
  int cmd    = server.arg("cmd").toInt();
  int target = server.arg("target").toInt();

  if (!(target == TARGET_ALL || validTarget(target))) {
    server.send(400, "text/plain", "This target does not exist.");
    return;
  }
  for (int i = 0; i < irCount; i++) {
    if (irMap[i].proto == proto && irMap[i].addr == (uint16_t)addr && irMap[i].cmd == (uint16_t)cmd) {
      irMap[i].target = target;
      saveConfig();
      irLearning = false;
      irLearned = false;
      server.send(200, "text/plain", "updated");
      return;
    }
  }
  if (irCount >= MAX_IR) {
    server.send(400, "text/plain", "You already have the maximum number of IR buttons (12).");
    return;
  }
  irMap[irCount].proto = proto;
  irMap[irCount].addr = (uint16_t)addr;
  irMap[irCount].cmd = (uint16_t)cmd;
  irMap[irCount].target = target;
  irCount++;
  saveConfig();
  irLearning = false;
  irLearned = false;
  Serial.printf("IR saved: proto=%d addr=%d cmd=%d -> %d\n", proto, addr, cmd, target);
  server.send(200, "text/plain", "OK");
}

void handleIrDel() {
  if (!checkAuth()) return;
  int id = server.arg("id").toInt();
  if (id < 0 || id >= irCount) { server.send(400, "text/plain", "bad id"); return; }
  for (int i = id; i < irCount - 1; i++) irMap[i] = irMap[i + 1];
  irCount--;
  saveConfig();
  server.send(200, "text/plain", "OK");
}

void handleIrClear() {
  if (!checkAuth()) return;
  irCount = 0;
  irLearning = false;
  irLearned = false;
  saveConfig();
  server.send(200, "text/plain", "OK");
}

// تغيير بِن مستقبل الـ IR
void handleIrPin() {
  if (!checkAuth()) return;
  String back = backLink("/ir");
  if (!server.hasArg("pin")) { sendMessagePage("Error", "No pin." + back); return; }
  int p = server.arg("pin").toInt();
  if (!isIrPinOk(p)) {
    sendMessagePage("Error", "GPIO " + String(p) + " can not be used for the IR receiver." + back);
    return;
  }
  if (p != irPin && pinUsedByDevice(p)) {
    sendMessagePage("Error", "GPIO " + String(p) + " is used by a relay, servo or button." + back);
    return;
  }
  prefs.putShort("irpin", (int16_t)p);
  Serial.printf("IR pin -> GPIO %d, restarting\n", p);
  sendMessagePage("Saved &#9989;",
    "IR receiver is now on <b>GPIO " + String(p) + "</b>. Move the receiver OUT wire to this pin.<br><br>"
    "Restarting... open <b>http://" + htmlEsc(devHost) + ".local</b> in 5 seconds.");
  delay(1500);
  ESP.restart();
}

// ================= جوجل =================
void handleGooglePage() {
  if (!checkAuth()) return;
  sendPage(GOOGLE_HTML);
}

void handleGoogleInfo() {
  if (!checkAuth()) return;
  String hint = sinricSecret.length() >= 4 ? sinricSecret.substring(sinricSecret.length() - 4) : String("");
  int count = 0;
  String j = "{\"key\":";
  j += jsonStr(sinricKey);
  j += ",\"secretHint\":";
  j += jsonStr(hint);
  j += ",\"devices\":[";
  for (int i = 0; i < gDevCount; i++) {
    if (validTarget(gDev[i].target)) count++;
    j += "{\"id\":" + jsonStr(gDev[i].id) + ",\"t\":" + String(gDev[i].target) + "}";
    if (i < gDevCount - 1) j += ",";
  }
  j += "],\"targets\":";
  j += targetsJson(false);
  j += ",\"count\":";
  j += count;
  j += ",\"cloud\":";
  j += cloudConnected ? "true" : "false";
  j += "}";
  server.send(200, "application/json", j);
}

void handleGoogleSave() {
  if (!checkAuth()) return;
  String back = backLink("/google");
  String k   = server.arg("key");    k.trim();
  String sec = server.arg("secret"); sec.trim();
  int gc = server.arg("gcount").toInt();

  if (k.length() > 0 && k.length() != 36) { sendMessagePage("Error", "App Key must be 36 characters." + back); return; }
  if (sec.length() > 0 && sec.length() < 36) { sendMessagePage("Error", "App Secret looks too short." + back); return; }
  if (gc < 0 || gc > MAX_GDEV) { sendMessagePage("Error", "Wrong device count." + back); return; }

  GoogleDev tmp[MAX_GDEV];
  for (int i = 0; i < gc; i++) {
    String id = server.arg("gi" + String(i)); id.trim();
    int t = server.arg("gt" + String(i)).toInt();
    if (id.length() != 24 || !validDeviceId(id)) {
      sendMessagePage("Error", "Device ID number " + String(i + 1) + " must be 24 characters (0-9 and a-f)." + back);
      return;
    }
    if (!validTarget(t)) {
      sendMessagePage("Error", "Device ID number " + String(i + 1) + " points to something that does not exist." + back);
      return;
    }
    for (int j = 0; j < i; j++) {
      if (tmp[j].id == id) { sendMessagePage("Error", "The same Device ID is written twice." + back); return; }
      if (tmp[j].target == t) {
        sendMessagePage("Error", "<b>" + htmlEsc(targetName(t)) + "</b> has two Google devices. Keep one." + back);
        return;
      }
    }
    tmp[i].id = id;
    tmp[i].target = t;
  }

  prefs.putString("skey", k);
  if (sec.length() > 0) prefs.putString("ssec", sec);
  gDevCount = gc;
  for (int i = 0; i < gc; i++) gDev[i] = tmp[i];
  saveConfig();

  Serial.println("Google settings saved -> restarting");
  sendMessagePage("Saved &#9989;",
    "Restarting now... wait 5 seconds then open <b>http://" + htmlEsc(devHost) + ".local</b><br><br>"
    "If you added or removed a device, say: <b>\"Hey Google, sync my devices\"</b>");
  delay(1500);
  ESP.restart();
}

void handleGoogleReset() {
  if (!checkAuth()) return;
  prefs.remove("skey");
  prefs.remove("ssec");
  prefs.remove("gcount");
  String k;
  for (int i = 0; i < MAX_GDEV; i++) {
    k = "gi" + String(i); prefs.remove(k.c_str());
    k = "gt" + String(i); prefs.remove(k.c_str());
  }
  Serial.println("Google settings reset to config.h -> restarting");
  sendMessagePage("Reset", "Back to the values in config.h. Restarting...");
  delay(1500);
  ESP.restart();
}

// ================= التحديث من الموقع =================
void handleUpdatePage() {
  if (!checkAuth()) return;
  sendPage(UPDATE_HTML);
}

void handleUpdateUpload() {
  HTTPUpload& up = server.upload();

  if (up.status == UPLOAD_FILE_START) {
    otaError = "";
    otaOk = false;
    otaRunning = false;
    if (!server.authenticate(adminUser.c_str(), adminPass.c_str())) { otaError = "Not authorized"; return; }
    String fn = up.filename;
    fn.toLowerCase();
    if (!fn.endsWith(".bin")) { otaError = "File must be .bin"; return; }
    Serial.printf("OTA: receiving %s\n", up.filename.c_str());
    buzzerHW(false);
    buzzing = false;
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) { otaError = Update.errorString(); return; }
    otaRunning = true;

  } else if (up.status == UPLOAD_FILE_WRITE) {
    if (!otaRunning) return;
    if (Update.write(up.buf, up.currentSize) != up.currentSize) {
      otaError = Update.errorString();
      Update.abort();
      otaRunning = false;
    }

  } else if (up.status == UPLOAD_FILE_END) {
    if (!otaRunning) return;
    if (Update.end(true)) {
      otaOk = true;
      Serial.printf("OTA: %u bytes OK\n", up.totalSize);
    } else {
      otaError = Update.errorString();
    }
    otaRunning = false;

  } else if (up.status == UPLOAD_FILE_ABORTED) {
    if (otaRunning) Update.abort();
    otaRunning = false;
    otaError = "Upload aborted";
  }
}

void handleUpdateDone() {
  if (!checkAuth()) return;
  if (!otaOk) {
    String e = otaError.length() > 0 ? otaError : String("No file received");
    Serial.println("OTA failed: " + e);
    server.send(500, "text/plain", "Update failed: " + e);
    return;
  }
  server.send(200, "text/plain", "OK");
  Serial.println("OTA done -> restarting");
  delay(1500);
  ESP.restart();
}

void handleNotFound() {
  String host = server.client().localIP().toString();
  server.sendHeader("Location", "http://" + host + "/", true);
  server.send(302, "text/plain", "");
}

// ================= تسجيل الصفحات =================
void setupWeb() {
  server.on("/theme.css", handleThemeCss);
  server.on("/theme.js", handleThemeJs);

  server.on("/", handleRoot);
  server.on("/api/state", sendState);
  server.on("/api/relay", handleRelay);
  server.on("/api/servo", handleServo);
  server.on("/api/servo/test", handleServoTest);
  server.on("/api/all", handleAll);
  server.on("/api/timer", handleTimer);

  server.on("/wifi", handleWifiPage);
  server.on("/api/wifi", handleWifiInfo);
  server.on("/api/scan", handleScan);
  server.on("/wifi/save", HTTP_POST, handleWifiSave);
  server.on("/wifi/forget", handleWifiForget);

  server.on("/device", handleDevicePage);
  server.on("/api/device", handleDeviceInfo);
  server.on("/device/save", HTTP_POST, handleDeviceSave);
  server.on("/device/reset", handleDeviceReset);

  server.on("/hardware", handleHwPage);
  server.on("/api/hardware", handleHwInfo);
  server.on("/hardware/save", HTTP_POST, handleHwSave);

  server.on("/ir", handleIrPage);
  server.on("/api/ir", handleIrInfo);
  server.on("/ir/learn", handleIrLearn);
  server.on("/ir/add", handleIrAdd);
  server.on("/ir/del", handleIrDel);
  server.on("/ir/clear", handleIrClear);
  server.on("/ir/pin", HTTP_POST, handleIrPin);

  server.on("/google", handleGooglePage);
  server.on("/api/google", handleGoogleInfo);
  server.on("/google/save", HTTP_POST, handleGoogleSave);
  server.on("/google/reset", handleGoogleReset);

  server.on("/update", HTTP_GET, handleUpdatePage);
  server.on("/update", HTTP_POST, handleUpdateDone, handleUpdateUpload);
  server.onNotFound(handleNotFound);
  server.begin();
}

void printBanner() {
  String base = "http://" + devHost + ".local";
  Serial.printf("=== %s %s ===\n", devName.c_str(), FW_VERSION);
  Serial.printf("Relays: %d | Servos: %d | Buttons: %d | IR buttons: %d (GPIO %d) | Google devices: %d\n",
                relayCount, servoCount, buttonCount, irCount, irPin, gDevCount);
  Serial.print("Backup WiFi: "); Serial.println(devName);
  Serial.println("Backup page: http://192.168.4.1");
  Serial.println("Home page:   " + base);
  Serial.println("Settings:    " + base + "/wifi");
  Serial.println("Device:      " + base + "/device");
  Serial.println("Hardware:    " + base + "/hardware");
  Serial.println("IR:          " + base + "/ir");
  Serial.println("Google:      " + base + "/google");
  Serial.println("Update:      " + base + "/update");
  Serial.print("MAC: "); Serial.println(WiFi.macAddress());
}