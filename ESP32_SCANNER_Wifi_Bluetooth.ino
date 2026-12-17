/*
  ESP32 WIFI + BLE SCANNER
  Target: ESP32 DevKit V1 / ESP-WROOM-32
  Recommended Arduino-ESP32 Core: 2.0.17

  AP: ESP32_SCANNER
  Password: Scanner123
  URL: http://192.168.4.1
*/

#include <Arduino.h>
#include <WiFi.h>

#include "Config.h"
#include "BleScanner.h"
#include "WebServerManager.h"

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(300);

  Serial.println();
  Serial.println(F("================================"));
  Serial.println(F(" ESP32 WIFI + BLE SCANNER"));
  Serial.println(F("================================"));

  WiFi.mode(WIFI_AP_STA);

  if (!WiFi.softAP(AP_SSID, AP_PASSWORD)) {
    Serial.println(F("[ERROR] Impossible de démarrer le point d'accès Wi-Fi."));
  } else {
    Serial.print(F("[AP] SSID : "));
    Serial.println(AP_SSID);
    Serial.print(F("[AP] IP   : "));
    Serial.println(WiFi.softAPIP());
  }

  initBleScanner();
  initWebServer();

  Serial.println(F("[READY] Connecte-toi au Wi-Fi ESP32_SCANNER"));
  Serial.println(F("[READY] Puis ouvre http://192.168.4.1"));
}

void loop() {
  handleWebServerClient();
}
