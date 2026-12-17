#pragma once

#include <Arduino.h>

const char HTML_CONTENT[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP32 Network Scanner</title>

  
</head>
<body>
<div class="container">
<h1>ESP32 NETWORK SCANNER</h1>

<div class="card">
  <p class="status">● Scanner opérationnel</p>
  <p>Point d'accès : ESP32_SCANNER</p>
  <p>Adresse : 192.168.4.1</p>
  <button id="wifiBtn" onclick="scanWifi()">SCAN WIFI</button>
  <button id="bleBtn" onclick="scanBle()">SCAN BLUETOOTH BLE</button>
</div>

<div class="card">
<h2>📡 Réseaux Wi-Fi</h2>
<p id="wifiStatus" class="small">En attente du scan...</p>
<div class="table-wrap">
<table>
<thead><tr><th>SSID</th><th>BSSID</th><th>RSSI</th><th>Canal</th><th>Sécurité</th></tr></thead>
<tbody id="wifiResults"></tbody>
</table>
</div>
</div>

<div class="card">
<h2>🔵 Appareils Bluetooth BLE</h2>
<p id="bleStatus" class="small">En attente du scan...</p>
<div class="table-wrap">
<table>
<thead><tr><th>Nom</th><th>Adresse MAC</th><th>RSSI</th></tr></thead>
<tbody id="bleResults"></tbody>
</table>
</div>
</div>

<p class="small">ESP32 Scanner | Wi-Fi 2.4 GHz | Bluetooth Low Energy</p>
</div>


  
</body>
</html>
)HTML";
