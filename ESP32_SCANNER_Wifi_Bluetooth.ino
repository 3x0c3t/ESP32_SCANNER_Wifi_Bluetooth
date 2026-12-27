/*
 * =========================================================
 * ESP32 WIFI + BLE SCANNER
 * =========================================================
 *
 * Target       : ESP32 DevKit V1 / ESP32-WROOM-32
 * WiFi Mode    : Station (STA)
 * IP           : DHCP
 * Hostname     : ESP32-SCANNER
 * Web Interface: HTTP
 * mDNS         : ESP32-SCANNER.local
 *
 * =========================================================
 */

#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>

#include "Config.h"
#include "BleScanner.h"
#include "WebServerManager.h"

// =========================================================
// GLOBAL VARIABLES
// =========================================================

unsigned long lastReconnectAttempt = 0;

bool mdnsStarted = false;

// =========================================================
// MDNS
// =========================================================

void startMDNS() {

    if (mdnsStarted) {
        return;
    }

    if (MDNS.begin(DEVICE_HOSTNAME)) {

        mdnsStarted = true;

        MDNS.addService("http", "tcp", WEB_SERVER_PORT);

        Serial.println(F("[MDNS] Service actif"));

        Serial.print(F("[MDNS] Hostname : "));
        Serial.println(DEVICE_HOSTNAME);

        Serial.print(F("[MDNS] Adresse : http://"));
        Serial.print(DEVICE_HOSTNAME);
        Serial.println(F(".local"));

    } else {

        Serial.println(F("[MDNS] Échec initialisation"));

    }
}

// =========================================================
// WIFI CONNECTION
// =========================================================

void connectWiFi() {

    Serial.println();
    Serial.println(F("[WIFI] Connexion au réseau..."));

    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);

    WiFi.setHostname(DEVICE_HOSTNAME);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long startAttempt = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startAttempt < WIFI_CONNECT_TIMEOUT_MS) {

        delay(500);
        Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {

        Serial.println(F("[WIFI] Connexion réussie"));

        Serial.print(F("[WIFI] SSID       : "));
        Serial.println(WiFi.SSID());

        Serial.print(F("[WIFI] Hostname   : "));
        Serial.println(WiFi.getHostname());

        Serial.print(F("[WIFI] Adresse IP : "));
        Serial.println(WiFi.localIP());

        Serial.print(F("[WIFI] Passerelle : "));
        Serial.println(WiFi.gatewayIP());

        Serial.print(F("[WIFI] RSSI       : "));
        Serial.print(WiFi.RSSI());
        Serial.println(F(" dBm"));

        Serial.print(F("[WIFI] MAC        : "));
        Serial.println(WiFi.macAddress());

        startMDNS();

        Serial.println();
        Serial.println(F("[WIFI] Interface Web disponible :"));

        Serial.print(F("http://"));
        Serial.println(WiFi.localIP());

        Serial.print(F("http://"));
        Serial.print(DEVICE_HOSTNAME);
        Serial.println(F(".local"));

    } else {

        Serial.println(F("[WIFI] Échec de connexion"));

    }

    lastReconnectAttempt = millis();
}

// =========================================================
// SETUP
// =========================================================

void setup() {

    Serial.begin(SERIAL_BAUD_RATE);

    delay(500);

    Serial.println();
    Serial.println(F("========================================"));
    Serial.println(F("       ESP32 WIFI + BLE SCANNER"));
    Serial.println(F("========================================"));

    Serial.print(F("[SYSTEM] Hostname : "));
    Serial.println(DEVICE_HOSTNAME);

    // WIFI
    connectWiFi();

    // BLUETOOTH LOW ENERGY
    Serial.println();
    Serial.println(F("[BLE] Initialisation..."));

    initBleScanner();

    Serial.println(F("[BLE] Initialisation terminée"));

    // WEB SERVER
    Serial.println();
    Serial.println(F("[HTTP] Initialisation du serveur..."));

    initWebServer();

    Serial.println(F("[HTTP] Serveur initialisé"));

    // READY
    Serial.println();
    Serial.println(F("========================================"));
    Serial.println(F("          SCANNER READY"));
    Serial.println(F("========================================"));

    if (WiFi.status() == WL_CONNECTED) {

        Serial.print(F("[READY] URL : http://"));
        Serial.println(WiFi.localIP());

        Serial.print(F("[READY] URL : http://"));
        Serial.print(DEVICE_HOSTNAME);
        Serial.println(F(".local"));

    } else {

        Serial.println(F("[WAIT] Wi-Fi non disponible"));

    }

    Serial.println(F("========================================"));
}

// =========================================================
// LOOP
// =========================================================

void loop() {

    // HTTP SERVER
    handleWebServerClient();

    // WIFI RECONNECTION
    if (WiFi.status() != WL_CONNECTED) {

        if (millis() - lastReconnectAttempt >=
            WIFI_RECONNECT_INTERVAL_MS) {

            Serial.println();
            Serial.println(F("[WIFI] Connexion perdue"));

            if (mdnsStarted) {
                MDNS.end();
                mdnsStarted = false;
            }

            Serial.println(F("[WIFI] Nouvelle tentative..."));

            connectWiFi();
        }
    }

    delay(2);
}