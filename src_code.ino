/*
 * =====================================================
 *  Rose SmartControlSys  v3.2
 *  ESP32 smart home controller
 *  Board:      ESP32 Dev Module
 *  Partition:  Minimal SPIFFS (1.9MB APP with OTA)
 *  Libraries:  SinricPro + IRremote (4.x)
 *
 *  الملف الوحيد اللي بتعدّل فيه: config.h
 * =====================================================
 */
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <ESPmDNS.h>
#include <Update.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>
#include <SinricProLock.h>
#include <IRremote.hpp>

#include "config.h"
#include "core.h"
#include "storage.h"
#include "hardware.h"
#include "ir.h"
#include "cloud.h"
#include "net.h"
#include "theme.h"
#include "pages.h"
#include "web.h"

void setup() {
  Serial.begin(115200);

  prefs.begin("rose", false);
  loadSettings();
  loadConfig();
  loadState();

  setupHardware();
  startupBeep();
  setupIR();

  startWiFi();
  dnsServer.start(53, "*", WiFi.softAPIP());

  setupWeb();
  setupSinric();
  printBanner();
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
  readButtons();
  readIR();
  handleWiFiStatus();
  handleCloud();
  handleBuzzer();
  handleIrTimeout();
  handleTimers();
}