# ESP32_SCANNER_Wifi_Bluetooth

Projet Arduino pour ESP32 DevKit V1 / ESP-WROOM-32.

## Structure
- `ESP32_SCANNER_Wifi_Bluetooth.ino` : point d'entrée.
- `Config.h` : paramètres.
- `WifiScanner.h/.cpp` : scan des points d'accès Wi-Fi.
- `BleScanner.h/.cpp` : scan des annonces Bluetooth Low Energy.
- `WebServerManager.h/.cpp` : serveur HTTP et API.
- `WebPage.h` : assemble les ressources web.
- `HTML.h` : structure HTML.
- `CSS.h` : styles CSS.
- `JS.h` : logique JavaScript.

## Configuration conseillée
- Carte : ESP32 Dev Module
- Arduino-ESP32 Core : 2.0.17
- Moniteur série : 115200 bauds

## Utilisation
1. Ouvrir `ESP32_SCANNER_Wifi_Bluetooth.ino` dans Arduino IDE.
2. Compiler et téléverser.
3. Se connecter au Wi-Fi `ESP32_SCANNER` (mot de passe `Scanner123`).
4. Ouvrir `http://192.168.4.1`.

## API
- `GET /api/wifi` : résultats du scan des points d'accès Wi-Fi.
- `GET /api/ble` : résultats des annonces BLE.

## Limites
Le scan Wi-Fi détecte les points d'accès qui émettent des trames de gestion, pas la liste des clients connectés à ces points d'accès.
Le scan Bluetooth de cette version est BLE uniquement, pas Bluetooth Classic.
Les résultats BLE correspondent aux annonces reçues pendant la fenêtre de scan ; ils ne garantissent pas la détection de tous les appareils présents.
