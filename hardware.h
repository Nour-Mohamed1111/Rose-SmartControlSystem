#pragma once
// =====================================================
//  الريلايات والسيرفوهات والبازر والزراير والتايمرات — متعدلش هنا
// =====================================================

void applyRelay(int i) {
  digitalWrite(relayCfg[i].pin, relayState[i] ? HIGH : LOW);
}

// ---------- السيرفو ----------
int servoAngle(int k) {
  return servoOn[k] ? servoCfg[k].openAngle : servoCfg[k].lockAngle;
}

void servoWriteRaw(int k, int angle) {
  if (k < 0 || k >= servoCount) return;
  angle = constrain(angle, 0, 180);
  int us = map(angle, 0, 180, CFG_SERVO_MIN_US, CFG_SERVO_MAX_US);
  uint32_t duty = (uint32_t)us * 65535UL / 20000UL;
#if ROSE_CORE3
  ledcWrite(servoCfg[k].pin, duty);
#else
  ledcWrite(SERVO_CH[k], duty);
#endif
}

void applyServo(int k) {
  servoWriteRaw(k, servoAngle(k));
}

// ---------- البازر ----------
void buzzerHW(bool on) {
  if (CFG_BUZZER_IS_ACTIVE) {
    digitalWrite(CFG_BUZZER_PIN, (on ^ CFG_BUZZER_ACTIVE_LOW) ? HIGH : LOW);
  } else {
    uint32_t d = on ? 128 : 0;
#if ROSE_CORE3
    ledcWrite(CFG_BUZZER_PIN, d);
#else
    ledcWrite(BUZZER_CHANNEL, d);
#endif
  }
}

void beepStart() {
  buzzerHW(true);
  buzzing = true;
  buzzStart = millis();
}

void handleBuzzer() {
  if (buzzing && millis() - buzzStart >= CFG_BUZZ_MS) {
    buzzerHW(false);
    buzzing = false;
  }
}

// زنة أول ما الجهاز يشتغل
void startupBeep() {
  buzzerHW(true);
  delay(STARTUP_BEEP_MS);
  buzzerHW(false);
}

// ---------- التشغيل ----------
void setupHardware() {
  for (int i = 0; i < relayCount; i++) {
    pinMode(relayCfg[i].pin, OUTPUT);
    applyRelay(i);
  }

  for (int b = 0; b < buttonCount; b++) {
    int p = buttonCfg[b].pin;
    pinMode(p, (p >= 34) ? INPUT : INPUT_PULLUP);
    delay(2);
    btnStable[b] = digitalRead(p);
    btnLastRead[b] = btnStable[b];
    btnChangeT[b] = millis();
  }

  for (int k = 0; k < servoCount; k++) {
#if ROSE_CORE3
    ledcAttachChannel(servoCfg[k].pin, 50, 16, SERVO_CH[k]);
#else
    ledcSetup(SERVO_CH[k], 50, 16);
    ledcAttachPin(servoCfg[k].pin, SERVO_CH[k]);
#endif
    applyServo(k);
  }

  if (CFG_BUZZER_IS_ACTIVE) {
    pinMode(CFG_BUZZER_PIN, OUTPUT);
  } else {
#if ROSE_CORE3
    ledcAttachChannel(CFG_BUZZER_PIN, BUZZ_FREQ, 8, BUZZER_CHANNEL);
#else
    ledcSetup(BUZZER_CHANNEL, BUZZ_FREQ, 8);
    ledcAttachPin(CFG_BUZZER_PIN, BUZZER_CHANNEL);
#endif
  }
  buzzerHW(false);
}

// ---------- أوامر موحّدة ----------
void setRelay(int i, bool on, const char* source, bool notifyCloud) {
  if (i < 0 || i >= relayCount) return;
  if (on == relayState[i]) return;
  relayState[i] = on;
  relayTimerEnd[i] = 0;   // أي تغيير في الجهاز بيلغي التايمر بتاعه
  applyRelay(i);
  saveState();
  beepStart();
  if (notifyCloud) cloudRelay(i);
  Serial.printf("%s -> %s  [%s]\n", relayCfg[i].name.c_str(), on ? "ON" : "OFF", source);
}

// on = true يعني OPEN (زاوية الفتح)، false يعني LOCK (زاوية القفل)
void setServo(int k, bool on, const char* source, bool notifyCloud) {
  if (k < 0 || k >= servoCount) return;
  if (on == servoOn[k]) return;
  servoOn[k] = on;
  servoTimerEnd[k] = 0;   // أي تغيير في الجهاز بيلغي التايمر بتاعه
  applyServo(k);
  saveState();
  beepStart();
  if (notifyCloud) cloudServo(k);
  Serial.printf("%s -> %s (%d deg)  [%s]\n", servoCfg[k].name.c_str(), on ? "OPEN" : "LOCKED", servoAngle(k), source);
}

// للزراير والريموت: يقلب أي هدف
void toggleTarget(int t, const char* source) {
  if (isRelayTarget(t)) {
    setRelay(t, !relayState[t], source);
  } else if (isServoTarget(t)) {
    int k = t - SERVO_BASE;
    setServo(k, !servoOn[k], source);
  }
}

// بيطفي الريلايات بس، ومش بيغير حالة الباب
void allOff(const char* source) {
  bool changed = false;
  for (int i = 0; i < relayCount; i++) {
    relayTimerEnd[i] = 0;
    if (relayState[i]) {
      relayState[i] = false;
      applyRelay(i);
      cloudRelay(i);
      changed = true;
    }
  }
  if (changed) {
    saveState();
    beepStart();
    Serial.printf("ALL OFF  [%s]\n", source);
  }
}

// ---------- التايمرات ----------
// بترجع الثواني الباقية، أو 0 لو مفيش تايمر
unsigned long timerLeft(unsigned long endAt) {
  if (endAt == 0) return 0;
  long d = (long)(endAt - millis());
  return d > 0 ? (unsigned long)((d + 999) / 1000) : 0;
}

unsigned long timerEndFromSeconds(long secs) {
  unsigned long e = millis() + (unsigned long)secs * 1000UL;
  return e == 0 ? 1 : e;
}

// secs = 0 يلغي التايمر.
// غير كده: التايمر يقلب الجهاز بعد المدة (المطفي يفتح، والشغال يطفي)
bool startTimer(int t, long secs) {
  if (secs < 0 || secs > MAX_TIMER_SEC) return false;
  if (isRelayTarget(t)) {
    if (secs > 0) relayTimerTarget[t] = !relayState[t];
    relayTimerEnd[t] = (secs > 0) ? timerEndFromSeconds(secs) : 0;
    return true;
  }
  if (isServoTarget(t)) {
    int k = t - SERVO_BASE;
    if (secs > 0) servoTimerTarget[k] = !servoOn[k];
    servoTimerEnd[k] = (secs > 0) ? timerEndFromSeconds(secs) : 0;
    return true;
  }
  return false;
}

void handleTimers() {
  unsigned long now = millis();
  for (int i = 0; i < relayCount; i++) {
    if (relayTimerEnd[i] != 0 && (long)(now - relayTimerEnd[i]) >= 0) {
      bool on = relayTimerTarget[i];
      relayTimerEnd[i] = 0;
      setRelay(i, on, "TIMER");
    }
  }
  for (int k = 0; k < servoCount; k++) {
    if (servoTimerEnd[k] != 0 && (long)(now - servoTimerEnd[k]) >= 0) {
      bool on = servoTimerTarget[k];
      servoTimerEnd[k] = 0;
      setServo(k, on, "TIMER");
    }
  }
}

// ---------- أزرار الـ ESP ----------
void onButton(int b) {
  toggleTarget(buttonCfg[b].target, "BUTTON");
}

void readButtons() {
  unsigned long now = millis();
  for (int b = 0; b < buttonCount; b++) {
    int p = buttonCfg[b].pin;
    bool r = digitalRead(p);
    if (r != btnLastRead[b]) {
      btnLastRead[b] = r;
      btnChangeT[b] = now;
    }
    if (now - btnChangeT[b] >= DEBOUNCE_MS && r != btnStable[b]) {
      btnStable[b] = r;
      bool trigger = buttonCfg[b].latching ? true : (r == LOW);
      if (trigger) onButton(b);
    }
  }
}