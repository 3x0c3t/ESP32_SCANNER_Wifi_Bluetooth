#include "WifiScanner.h"

#include <WiFi.h>

static String jsonEscape(const String& input) {
  String output;
  output.reserve(input.length() + 8);

  for (size_t i = 0; i < input.length(); ++i) {
    const char c = input[i];

    switch (c) {
      case '\\': output += F("\\\\"); break;
      case '"':  output += F("\\\""); break;
      case '\n': output += F("\\n"); break;
      case '\r': output += F("\\r"); break;
      case '\t': output += F("\\t"); break;
      default:
        if ((uint8_t)c >= 0x20) output += c;
        break;
    }
  }
  return output;
}

static const char* securityName(wifi_auth_mode_t type) {
  switch (type) {
    case WIFI_AUTH_OPEN:            return "OPEN";
    case WIFI_AUTH_WEP:             return "WEP";
    case WIFI_AUTH_WPA_PSK:         return "WPA";
    case WIFI_AUTH_WPA2_PSK:        return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:    return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2 ENTERPRISE";
    case WIFI_AUTH_WPA3_PSK:        return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK:   return "WPA2/WPA3";
    default:                        return "UNKNOWN";
  }
}

String scanWifiNetworks() {
  Serial.println(F("[WIFI] Scan en cours..."));

  // Le second paramètre permet d'inclure les réseaux au SSID masqué.
  const int count = WiFi.scanNetworks(false, true);

  String json;
  json.reserve(128 + (count > 0 ? count * 160 : 0));

  json = "{\"count\":";
  json += String(count < 0 ? 0 : count);
  json += ",\"networks\":[";

  for (int i = 0; i < count; ++i) {
    if (i > 0) json += ',';

    json += "{\"ssid\":\"";
    json += jsonEscape(WiFi.SSID(i));
    json += "\",\"bssid\":\"";
    json += WiFi.BSSIDstr(i);
    json += "\",\"rssi\":";
    json += String(WiFi.RSSI(i));
    json += ",\"channel\":";
    json += String(WiFi.channel(i));
    json += ",\"security\":\"";
    json += securityName(WiFi.encryptionType(i));
    json += "\"}";
  }

  json += "]}";

  WiFi.scanDelete();

  Serial.printf("[WIFI] %d réseau(x) détecté(s)\n", count > 0 ? count : 0);
  return json;
}
