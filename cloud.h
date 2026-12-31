#pragma once
// =====================================================
//  جوجل (Sinric Pro) — متعدلش هنا
//  الريلاي = جهاز Switch، والسيرفو = جهاز Smart Lock
// =====================================================

void loadSinricSettings() {
  sinricKey    = prefs.getString("skey", CFG_SINRIC_KEY);
  sinricSecret = prefs.getString("ssec", CFG_SINRIC_SECRET);
  sinricKey.trim();
  sinricSecret.trim();
}

bool sinricConfigured() {
  return sinricKey.length() > 0 && sinricSecret.length() > 0;
}

void cloudRelay(int i) {
  if (!sinricEnabled || !cloudConnected) return;
  int g = gDevForTarget(i);
  if (g < 0) return;
  SinricProSwitch& sw = SinricPro[gDev[g].id];
  sw.sendPowerStateEvent(relayState[i]);
}

void cloudServo(int k) {
  if (!sinricEnabled || !cloudConnected) return;
  int g = gDevForTarget(SERVO_BASE + k);
  if (g < 0) return;
  SinricProLock& lk = SinricPro[gDev[g].id];
  lk.sendLockStateEvent(!servoOn[k]);   // مقفول = OFF
}

void syncAllToCloud() {
  for (int i = 0; i < relayCount; i++) cloudRelay(i);
  for (int k = 0; k < servoCount; k++) cloudServo(k);
}

bool onPowerState(const String& deviceId, bool& state) {
  int g = gDevForId(deviceId);
  if (g < 0) return false;
  int t = gDev[g].target;
  if (!isRelayTarget(t)) return false;
  setRelay(t, state, "GOOGLE", false);
  return true;
}

bool onLockState(const String& deviceId, bool& lockState) {
  int g = gDevForId(deviceId);
  if (g < 0) return false;
  int t = gDev[g].target;
  if (!isServoTarget(t)) return false;
  int k = t - SERVO_BASE;
  bool wantOpen = !lockState;
  Serial.printf("GOOGLE %s -> %s\n", servoCfg[k].name.c_str(), lockState ? "LOCK" : "OPEN");
  if (wantOpen == servoOn[k]) {
    applyServo(k);
    beepStart();
  } else {
    setServo(k, wantOpen, "GOOGLE", false);
  }
  return true;
}

void setupSinric() {
  loadSinricSettings();
  if (!sinricConfigured()) {
    Serial.println("Sinric Pro: no keys, Google disabled (open /google)");
    return;
  }
  int count = 0;
  for (int i = 0; i < gDevCount; i++) {
    int t = gDev[i].target;
    if (isRelayTarget(t)) {
      SinricProSwitch& sw = SinricPro[gDev[i].id];
      sw.onPowerState(onPowerState);
      count++;
    } else if (isServoTarget(t)) {
      SinricProLock& lk = SinricPro[gDev[i].id];
      lk.onLockState(onLockState);
      count++;
    }
  }
  SinricPro.onConnected([]() {
    cloudConnected = true;
    needCloudSync = true;
    Serial.println("Sinric Pro: connected (Google ready)");
  });
  SinricPro.onDisconnected([]() {
    cloudConnected = false;
    Serial.println("Sinric Pro: disconnected");
  });
  SinricPro.restoreDeviceStates(false);
  SinricPro.begin(sinricKey, sinricSecret);
  sinricEnabled = true;
  Serial.printf("Sinric Pro: %d devices registered\n", count);
}

void handleCloud() {
  if (sinricEnabled && homeConnected()) {
    SinricPro.handle();
  }
  if (needCloudSync && cloudConnected) {
    needCloudSync = false;
    syncAllToCloud();
  }
}