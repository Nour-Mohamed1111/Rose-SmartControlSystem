#pragma once
// =====================================================
//  الحفظ والقراية من ذاكرة الـ ESP32 (NVS) — متعدلش هنا
// =====================================================

// ---------- إعدادات الجهاز ----------
void loadSettings() {
  devName   = prefs.getString("dname", CFG_DEVICE_NAME);
  devHost   = prefs.getString("dhost", CFG_HOST_NAME);
  adminUser = prefs.getString("auser", CFG_ADMIN_USER);
  adminPass = prefs.getString("apass", CFG_ADMIN_PASS);
  apPass    = prefs.getString("appw",  CFG_AP_PASS);
  irPin     = (int)prefs.getShort("irpin", (int16_t)CFG_IR_PIN);

  devName.trim();
  devHost.trim();
  adminUser.trim();

  if (devName.length() == 0 || devName.length() > 32) devName = CFG_DEVICE_NAME;
  if (!validHost(devHost)) devHost = validHost(CFG_HOST_NAME) ? String(CFG_HOST_NAME) : String("smartcontrol");
  if (adminUser.length() == 0) adminUser = CFG_ADMIN_USER;
  if (!isIrPinOk(irPin)) irPin = CFG_IR_PIN;
}

// ---------- الريلايات والسيرفوهات والزراير والـ IR وجوجل ----------
void saveConfig() {
  String k;
  prefs.putUShort("rcount", (uint16_t)relayCount);
  for (int i = 0; i < MAX_RELAYS; i++) {
    k = "rn" + String(i);
    if (i < relayCount) prefs.putString(k.c_str(), relayCfg[i].name); else prefs.remove(k.c_str());
    k = "rp" + String(i);
    if (i < relayCount) prefs.putUShort(k.c_str(), (uint16_t)relayCfg[i].pin); else prefs.remove(k.c_str());
    k = "rs" + String(i);
    prefs.remove(k.c_str());   // Google IDs مكانها صفحة /google
  }

  prefs.putUShort("scount", (uint16_t)servoCount);
  for (int i = 0; i < MAX_SERVOS; i++) {
    bool keep = i < servoCount;
    k = "sn" + String(i);
    if (keep) prefs.putString(k.c_str(), servoCfg[i].name); else prefs.remove(k.c_str());
    k = "sp" + String(i);
    if (keep) prefs.putUShort(k.c_str(), (uint16_t)servoCfg[i].pin); else prefs.remove(k.c_str());
    k = "sa" + String(i);
    if (keep) prefs.putUShort(k.c_str(), (uint16_t)servoCfg[i].openAngle); else prefs.remove(k.c_str());
    k = "sb" + String(i);
    if (keep) prefs.putUShort(k.c_str(), (uint16_t)servoCfg[i].lockAngle); else prefs.remove(k.c_str());
  }

  prefs.putUShort("bcount", (uint16_t)buttonCount);
  for (int i = 0; i < MAX_BUTTONS; i++) {
    k = "bp" + String(i);
    if (i < buttonCount) prefs.putUShort(k.c_str(), (uint16_t)buttonCfg[i].pin); else prefs.remove(k.c_str());
    k = "bt" + String(i);
    if (i < buttonCount) prefs.putShort(k.c_str(), (int16_t)buttonCfg[i].target); else prefs.remove(k.c_str());
    k = "bl" + String(i);
    if (i < buttonCount) prefs.putBool(k.c_str(), buttonCfg[i].latching); else prefs.remove(k.c_str());
  }

  prefs.putUShort("ircount", (uint16_t)irCount);
  for (int i = 0; i < MAX_IR; i++) {
    k = "irp" + String(i);
    if (i < irCount) prefs.putShort(k.c_str(), (int16_t)irMap[i].proto); else prefs.remove(k.c_str());
    k = "ira" + String(i);
    if (i < irCount) prefs.putUShort(k.c_str(), irMap[i].addr); else prefs.remove(k.c_str());
    k = "irc" + String(i);
    if (i < irCount) prefs.putUShort(k.c_str(), irMap[i].cmd); else prefs.remove(k.c_str());
    k = "irt" + String(i);
    if (i < irCount) prefs.putShort(k.c_str(), (int16_t)irMap[i].target); else prefs.remove(k.c_str());
  }

  prefs.putUShort("gcount", (uint16_t)gDevCount);
  for (int i = 0; i < MAX_GDEV; i++) {
    k = "gi" + String(i);
    if (i < gDevCount) prefs.putString(k.c_str(), gDev[i].id); else prefs.remove(k.c_str());
    k = "gt" + String(i);
    if (i < gDevCount) prefs.putShort(k.c_str(), (int16_t)gDev[i].target); else prefs.remove(k.c_str());
  }
}

// القفل في النسخ القديمة كان رقمه -1، دلوقتي بقى أول سيرفو
int fixOldTarget(int t, bool& changed) {
  if (t == TARGET_LOCK_OLD) { changed = true; return SERVO_BASE; }
  return t;
}

void loadConfig() {
  String k;
  bool changed = false;

  // ---------- الريلايات ----------
  int defCount = DEF_RELAY_COUNT > MAX_RELAYS ? MAX_RELAYS : DEF_RELAY_COUNT;
  if (defCount < 1) defCount = 1;
  int rc = (int)prefs.getUShort("rcount", (uint16_t)defCount);
  if (rc < 1 || rc > MAX_RELAYS) rc = defCount;
  relayCount = rc;
  for (int i = 0; i < relayCount; i++) {
    String defName = (i < DEF_RELAY_COUNT) ? String(CFG_RELAYS[i].name) : ("Relay " + String(i + 1));
    int    defPin  = (i < DEF_RELAY_COUNT) ? CFG_RELAYS[i].pin : 2;
    k = "rn" + String(i);
    relayCfg[i].name = prefs.getString(k.c_str(), defName);
    relayCfg[i].name.trim();
    k = "rp" + String(i);
    relayCfg[i].pin = (int)prefs.getUShort(k.c_str(), (uint16_t)defPin);
  }

  // ---------- السيرفوهات ----------
  if (prefs.isKey("scount")) {
    int sc = (int)prefs.getUShort("scount", 0);
    if (sc < 0) sc = 0;
    if (sc > MAX_SERVOS) sc = MAX_SERVOS;
    servoCount = sc;
    for (int i = 0; i < servoCount; i++) {
      k = "sn" + String(i);
      servoCfg[i].name = prefs.getString(k.c_str(), "Servo " + String(i + 1));
      servoCfg[i].name.trim();
      if (servoCfg[i].name.length() == 0) servoCfg[i].name = "Servo " + String(i + 1);
      k = "sp" + String(i);
      servoCfg[i].pin = (int)prefs.getUShort(k.c_str(), (uint16_t)CFG_SERVO_PIN);
      k = "sa" + String(i);
      servoCfg[i].openAngle = constrain((int)prefs.getUShort(k.c_str(), (uint16_t)CFG_SERVO_OPEN_ANGLE), 0, 180);
      k = "sb" + String(i);
      servoCfg[i].lockAngle = constrain((int)prefs.getUShort(k.c_str(), (uint16_t)CFG_SERVO_LOCK_ANGLE), 0, 180);
    }
  } else {
    // أول تشغيل: السيرفو اللي في config.h
    bool had = prefs.getBool("srv", CFG_SERVO_ENABLED);
    servoCount = had ? 1 : 0;
    servoCfg[0].name = prefs.getString("lname", CFG_LOCK_NAME);
    servoCfg[0].name.trim();
    if (servoCfg[0].name.length() == 0) servoCfg[0].name = "Lock";
    servoCfg[0].pin = CFG_SERVO_PIN;
    servoCfg[0].openAngle = constrain(CFG_SERVO_OPEN_ANGLE, 0, 180);
    servoCfg[0].lockAngle = constrain(CFG_SERVO_LOCK_ANGLE, 0, 180);
    prefs.putBool("ss0", !prefs.getBool("lock", true));   // مفتوح = ON
    changed = true;
  }

  // ---------- الزراير ----------
  if (prefs.isKey("bcount")) {
    int bc = (int)prefs.getUShort("bcount", 0);
    if (bc < 0) bc = 0;
    if (bc > MAX_BUTTONS) bc = MAX_BUTTONS;
    buttonCount = bc;
    for (int i = 0; i < buttonCount; i++) {
      k = "bp" + String(i);
      buttonCfg[i].pin = (int)prefs.getUShort(k.c_str(), 17);
      k = "bt" + String(i);
      buttonCfg[i].target = fixOldTarget((int)prefs.getShort(k.c_str(), 0), changed);
      k = "bl" + String(i);
      buttonCfg[i].latching = prefs.getBool(k.c_str(), true);
    }
  } else if (CFG_BUTTON_PIN >= 0) {
    buttonCount = 1;
    buttonCfg[0].pin = CFG_BUTTON_PIN;
    buttonCfg[0].target = fixOldTarget(CFG_BUTTON_TARGET, changed);
    buttonCfg[0].latching = CFG_BUTTON_LATCHING;
  } else {
    buttonCount = 0;
  }

  // ---------- الـ IR ----------
  int ic = (int)prefs.getUShort("ircount", 0);
  if (ic < 0) ic = 0;
  if (ic > MAX_IR) ic = MAX_IR;
  irCount = ic;
  for (int i = 0; i < irCount; i++) {
    k = "irp" + String(i);
    irMap[i].proto = (int)prefs.getShort(k.c_str(), IR_UNKNOWN);
    k = "ira" + String(i);
    irMap[i].addr = prefs.getUShort(k.c_str(), 0);
    k = "irc" + String(i);
    irMap[i].cmd = prefs.getUShort(k.c_str(), 0);
    k = "irt" + String(i);
    irMap[i].target = fixOldTarget((int)prefs.getShort(k.c_str(), 0), changed);
  }

  // ---------- جوجل ----------
  gDevCount = 0;
  if (prefs.isKey("gcount")) {
    int gc = (int)prefs.getUShort("gcount", 0);
    if (gc < 0) gc = 0;
    if (gc > MAX_GDEV) gc = MAX_GDEV;
    for (int i = 0; i < gc; i++) {
      k = "gi" + String(i);
      String id = prefs.getString(k.c_str(), "");
      id.trim();
      k = "gt" + String(i);
      int t = (int)prefs.getShort(k.c_str(), (int16_t)TARGET_GONE);
      if (id.length() != 24) continue;
      gDev[gDevCount].id = id;
      gDev[gDevCount].target = t;
      gDevCount++;
    }
  } else {
    // أول تشغيل: IDs الريلايات اللي في config.h + Lock ID
    for (int i = 0; i < relayCount && gDevCount < MAX_GDEV; i++) {
      String defId = (i < DEF_RELAY_COUNT) ? String(CFG_RELAYS[i].sinricId) : String("");
      k = "rs" + String(i);
      String id = prefs.getString(k.c_str(), defId);
      id.trim();
      if (id.length() == 24 && validDeviceId(id) && gDevForId(id) < 0) {
        gDev[gDevCount].id = id;
        gDev[gDevCount].target = i;
        gDevCount++;
      }
    }
    if (servoCount > 0 && gDevCount < MAX_GDEV) {
      String id = prefs.getString("slock", CFG_LOCK_ID);
      id.trim();
      if (id.length() == 24 && validDeviceId(id) && gDevForId(id) < 0) {
        gDev[gDevCount].id = id;
        gDev[gDevCount].target = SERVO_BASE;
        gDevCount++;
      }
    }
    changed = true;
  }

  if (changed) {
    saveConfig();
    prefs.remove("srv");
    prefs.remove("lname");
    prefs.remove("lock");
    prefs.remove("slock");
  }
}

// ---------- حالة الريلايات والسيرفوهات والواي فاي ----------
void loadState() {
  char key[8];
  for (int i = 0; i < MAX_RELAYS; i++) {
    sprintf(key, "r%d", i);
    relayState[i] = (i < relayCount) ? prefs.getBool(key, false) : false;
  }
  for (int k = 0; k < MAX_SERVOS; k++) {
    sprintf(key, "ss%d", k);
    servoOn[k] = (k < servoCount) ? prefs.getBool(key, false) : false;
  }
  staSsid = prefs.getString("ssid", "");
  staPass = prefs.getString("pass", "");
}

void saveState() {
  char key[8];
  for (int i = 0; i < relayCount; i++) {
    sprintf(key, "r%d", i);
    prefs.putBool(key, relayState[i]);
  }
  for (int k = 0; k < servoCount; k++) {
    sprintf(key, "ss%d", k);
    prefs.putBool(key, servoOn[k]);
  }
}