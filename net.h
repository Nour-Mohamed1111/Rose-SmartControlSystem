#pragma once
// =====================================================
//  الواي فاي — متعدلش هنا
// =====================================================

void startWiFi() {
  WiFi.setHostname(devHost.c_str());
  WiFi.mode(WIFI_AP_STA);

  if (apPass.length() >= 8) {
    WiFi.softAP(devName.c_str(), apPass.c_str());
  } else {
    WiFi.softAP(devName.c_str());
    Serial.println("WARNING: backup WiFi has NO password (needs 8+ characters)");
  }
  WiFi.setAutoReconnect(true);

  if (staSsid.length() > 0) {
    Serial.print("Connecting to home WiFi: ");
    Serial.println(staSsid);
    WiFi.begin(staSsid.c_str(), staPass.c_str());
    lastReconnectTry = millis();
  } else {
    Serial.println("No home WiFi saved. Open http://192.168.4.1/wifi");
  }
}

void handleWiFiStatus() {
  bool c = homeConnected();

  if (c && !wasConnected) {
    Serial.print("Home WiFi connected! IP: ");
    Serial.println(WiFi.localIP());
    if (!mdnsStarted && MDNS.begin(devHost.c_str())) {
      MDNS.addService("http", "tcp", 80);
      mdnsStarted = true;
      Serial.println("Open: http://" + devHost + ".local");
    }
  }
  if (!c && wasConnected) {
    Serial.println("Home WiFi lost... reconnecting");
    cloudConnected = false;
  }
  wasConnected = c;

  if (!c && staSsid.length() > 0 && millis() - lastReconnectTry > 60000) {
    lastReconnectTry = millis();
    WiFi.begin(staSsid.c_str(), staPass.c_str());
  }
}