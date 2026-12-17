#pragma once

#include <Arduino.h>

// Initialise le scanner BLE.
void initBleScanner();

// Effectue un scan BLE et retourne les résultats en JSON.
String scanBleDevices();
