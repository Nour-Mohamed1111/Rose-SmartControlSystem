#pragma once
// =====================================================
//  مستقبل الـ IR — متعدلش هنا
// =====================================================

void setupIR() {
  IrReceiver.begin(irPin, false);
  Serial.printf("IR: receiver on GPIO %d\n", irPin);
}

void readIR() {
  if (!IrReceiver.decode()) return;

  int      proto = (int)IrReceiver.decodedIRData.protocol;
  uint16_t cmd   = IrReceiver.decodedIRData.command;
  uint16_t addr  = IrReceiver.decodedIRData.address;
  bool     rep   = (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT) != 0;

  if (proto != IR_UNKNOWN && !rep) {
    if (irLearning) {
      irLearnedCmd = cmd;
      irLearnedAddr = addr;
      irLearnedProto = proto;
      irLearned = true;
      Serial.printf("IR LEARN: proto=%d addr=%u cmd=%u\n", proto, addr, cmd);
    } else {
      for (int i = 0; i < irCount; i++) {
        if (irMap[i].proto == proto && irMap[i].addr == addr && irMap[i].cmd == cmd) {
          int t = irMap[i].target;
          if (t == TARGET_ALL) allOff("IR");
          else toggleTarget(t, "IR");
          break;
        }
      }
    }
  }
  IrReceiver.resume();
}

// وضع التعليم بيقفل لوحده بعد 30 ثانية
void handleIrTimeout() {
  static unsigned long learnStart = 0;
  if (irLearning) {
    if (learnStart == 0) learnStart = millis();
    if (millis() - learnStart > 30000) { irLearning = false; learnStart = 0; }
  } else {
    learnStart = 0;
  }
}