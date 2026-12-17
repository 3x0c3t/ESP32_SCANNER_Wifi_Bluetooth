#include "BleScanner.h"

#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

#include "Config.h"

// ============================================================
// VARIABLES GLOBALES
// ============================================================

static BLEScan* bleScan = nullptr;


// ============================================================
// ÉCHAPPEMENT JSON
// ============================================================

static String jsonEscape(const String& input) {
  String output;
  output.reserve(input.length() + 8);

  for (size_t i = 0; i < input.length(); ++i) {
    const char c = input[i];

    switch (c) {
      case '\\':
        output += F("\\\\");
        break;

      case '"':
        output += F("\\\"");
        break;

      case '\n':
        output += F("\\n");
        break;

      case '\r':
        output += F("\\r");
        break;

      case '\t':
        output += F("\\t");
        break;

      default:
        if ((uint8_t)c >= 0x20) {
          output += c;
        }
        break;
    }
  }

  return output;
}


// ============================================================
// INITIALISATION BLE
// ============================================================

void initBleScanner() {

  Serial.println(F("[BLE] Initialisation..."));

  BLEDevice::init(BLE_DEVICE_NAME);

  bleScan = BLEDevice::getScan();

  if (bleScan == nullptr) {
    Serial.println(F("[BLE] ERREUR : scanner indisponible."));
    return;
  }

  // Configuration du scan
  bleScan->setActiveScan(true);
  bleScan->setInterval(100);
  bleScan->setWindow(99);

  Serial.println(F("[BLE] Scanner BLE prêt."));
}


// ============================================================
// SCAN DES APPAREILS BLE
// ============================================================

String scanBleDevices() {

  if (bleScan == nullptr) {
    return "{\"count\":0,\"devices\":[],\"error\":\"BLE non initialise\"}";
  }

  Serial.println(F("[BLE] Scan en cours..."));

  // ESP32 Arduino Core 3.x :
  // start() retourne un pointeur BLEScanResults*
  BLEScanResults* results = bleScan->start(BLE_SCAN_SECONDS, false);

  if (results == nullptr) {
    Serial.println(F("[BLE] Erreur pendant le scan."));

    return "{\"count\":0,\"devices\":[],\"error\":\"Echec du scan BLE\"}";
  }

  const int count = results->getCount();

  Serial.printf("[BLE] %d appareil(s) détecté(s).\n", count);

  // ==========================================================
  // CONSTRUCTION JSON
  // ==========================================================

  String json;
  json.reserve(128 + count * 120);

  json = "{\"count\":";
  json += String(count);
  json += ",\"devices\":[";

  for (int i = 0; i < count; ++i) {

    BLEAdvertisedDevice device = results->getDevice(i);

    if (i > 0) {
      json += ',';
    }

    // Nom Bluetooth
    String name;

    if (device.haveName()) {
      name = String(device.getName().c_str());
    }

    // Adresse MAC
    String mac = String(device.getAddress().toString().c_str());

    // Puissance du signal
    int rssi = device.getRSSI();

    // Ajout au JSON
    json += "{\"name\":\"";
    json += jsonEscape(name);

    json += "\",\"mac\":\"";
    json += mac;

    json += "\",\"rssi\":";
    json += String(rssi);

    json += "}";
  }

  json += "]}";

  // ==========================================================
  // LIBÉRATION MÉMOIRE
  // ==========================================================

  bleScan->clearResults();

  Serial.println(F("[BLE] Scan terminé."));

  return json;
}