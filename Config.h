#pragma once

// =========================================================
// WIFI STATION CONFIGURATION
// =========================================================

// NOM sur le réseau
#define DEVICE_HOSTNAME "ESP32-SCANNER"
#define BLE_DEVICE_NAME "ESP32_SCANNER"

// Identifiants du réseau Wi-Fi auquel se connecter
// RETIRER LES "//" Pour activer votre réseau
// #define WIFI_SSID "WIFI_SSID"
// #define WIFI_PASSWORD "WIFI_PASSWORD"


// Délai de connexion initiale
#define WIFI_CONNECT_TIMEOUT_MS 20000

// Tentative de reconnexion
#define WIFI_RECONNECT_INTERVAL_MS 15000

// Serveur HTTP
#define WEB_SERVER_PORT 80

// Port série
#define SERIAL_BAUD_RATE 115200

// Durées des scans
#define BLE_SCAN_SECONDS 4
