#pragma once

#include <Arduino.h>

struct ScanSettings {
    bool wifiEnabled;
    bool bleEnabled;

    uint32_t wifiInterval;
    uint32_t bleInterval;
};

void initScanManager();
void loopScanManager();

String getWifiScanResults();
String getBleScanResults();

String getScanSettingsJSON();

void updateScanSettings(
    bool wifiEnabled,
    uint32_t wifiInterval,
    bool bleEnabled,
    uint32_t bleInterval
);

void runWifiScanNow();
void runBleScanNow();