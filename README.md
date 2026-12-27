# -3xØc3t- ESP32 NETWORK SCANNER

**ESP32 Wi-Fi & Bluetooth Low Energy Scanner**

Scanner de réseaux Wi-Fi et de périphériques Bluetooth Low Energy (BLE), équipé d'une interface Web embarquée et d'un système de reconnexion Wi-Fi automatique.

![ESP32](https://img.shields.io/badge/Hardware-ESP32-blue)
![Arduino](https://img.shields.io/badge/Framework-Arduino-00979D)
![WiFi](https://img.shields.io/badge/WiFi-2.4GHz-orange)
![Bluetooth](https://img.shields.io/badge/Bluetooth-BLE-blue)
![Interface](https://img.shields.io/badge/Web-HTML%20%7C%20CSS%20%7C%20JS-green)

---

## 1. Présentation

Ce projet utilise un ESP32 pour détecter les réseaux Wi-Fi environnants et les appareils Bluetooth Low Energy.

Les résultats sont accessibles depuis une interface Web hébergée directement sur le microcontrôleur.

L'ESP32 se connecte à un réseau Wi-Fi existant en mode Station (STA).

Le système prend en charge deux réseaux Wi-Fi avec priorité automatique et reconnexion en cas de perte de connexion.

**Objectifs :**
- Scanner les réseaux Wi-Fi environnants.
- Détecter les appareils Bluetooth BLE.
- Afficher les informations dans une interface Web.
- Permettre l'accès depuis le réseau local.
- Assurer une reconnexion Wi-Fi automatique.
- Maintenir le service mDNS après reconnexion.

---

## 2. Matériel

| Élément | Configuration |
|---|---|
| Carte | ESP32 DevKit V1 |
| Microcontrôleur | ESP-WROOM-32 |
| Processeur | Dual-Core Xtensa LX6 |
| Wi-Fi | 2.4 GHz 802.11 b/g/n |
| Bluetooth | Bluetooth Classic + BLE matériel |
| Scanner implémenté | BLE |
| Flash | 4 MB |
| RAM | 520 KB SRAM |

### Configuration Arduino IDE

| Paramètre | Valeur |
|---|---|
| Board | ESP32 Dev Module |
| Flash Size | 4MB |
| CPU Frequency | 240 MHz |
| Upload Speed | 460800 |
| Core Debug Level | None |
| Partition Scheme | Adapté à la taille du firmware |

---

## 3. Environnement logiciel

| Logiciel | Configuration |
|---|---|
| OS | Ubuntu Linux |
| IDE | Arduino IDE / Arduino CLI |
| Framework | Arduino |
| ESP32 Core | 3.x |
| Langage | C++ |
| Interface | HTML / CSS / JavaScript |
| Serveur HTTP | WebServer |
| mDNS | ESPmDNS |
| Bluetooth | ESP32 BLE |

Le projet utilise les API du framework Arduino ESP32.

La compatibilité doit être vérifiée avec la version exacte du core utilisée pour la compilation.

---

## 4. Architecture du projet

```text
ESP32_SCANNER_Wifi_Bluetooth/
│
├── ESP32_SCANNER_Wifi_Bluetooth.ino
│
├── Config.h
│
├── WifiScanner.h
├── WifiScanner.cpp
│
├── BleScanner.h
├── BleScanner.cpp
│
├── ScanManager.h
├── ScanManager.cpp
│
├── WebServerManager.h
├── WebServerManager.cpp
│
├── WebPage.h
├── HTML.h
├── CSS.h
├── JS.h
│
└── README.md
```

### Description des fichiers

| Fichier | Fonction |
|---|---|
| `.ino` | Programme principal et gestion des connexions |
| `Config.h` | Configuration générale et paramètres Wi-Fi |
| `WifiScanner.h/.cpp` | Scanner des réseaux Wi-Fi |
| `BleScanner.h/.cpp` | Scanner Bluetooth Low Energy |
| `ScanManager.h/.cpp` | Gestion des opérations de scan |
| `WebServerManager.h/.cpp` | Serveur HTTP et API |
| `WebPage.h` | Assemblage de la page Web |
| `HTML.h` | Structure HTML |
| `CSS.h` | Mise en forme de l'interface |
| `JS.h` | Interactions et gestion des résultats |

---

## 5. Gestion des connexions Wi-Fi

L'ESP32 fonctionne en mode Station (STA).

Deux réseaux Wi-Fi peuvent être configurés.

### Priorité des réseaux

| Ordre | Réseau | Fonction |
|---|---|---|
| 1 | Wi-Fi Network 1 | Réseau prioritaire |
| 2 | Wi-Fi Network 2 | Réseau secondaire |

### Cycle de connexion

1. Tentative de connexion au réseau 1.
2. Attente maximale de 10 secondes.
3. En cas d'échec, tentative sur le réseau 2.
4. Attente maximale de 10 secondes.
5. Si les deux réseaux échouent, nouvelle tentative après 5 secondes.
6. En cas de perte de connexion, reprise du cycle depuis le réseau 1.

### Configuration

Les paramètres sont définis dans `Config.h`.

```cpp
#define DEVICE_HOSTNAME "ESP32-SCANNER"
#define BLE_DEVICE_NAME "ESP32_SCANNER"

#define WIFI_SSID_1 "YOUR_WIFI_1"
#define WIFI_PASSWORD_1 "YOUR_PASSWORD_1"

#define WIFI_SSID_2 "YOUR_WIFI_2"
#define WIFI_PASSWORD_2 "YOUR_PASSWORD_2"

#define WIFI_CONNECT_TIMEOUT_MS 10000
#define WIFI_RECONNECT_INTERVAL_MS 5000

#define WEB_SERVER_PORT 80
#define SERIAL_BAUD_RATE 115200

#define BLE_SCAN_SECONDS 4
```

Remplacer les identifiants par ceux des réseaux utilisés.

Ne jamais publier de véritables identifiants Wi-Fi dans un dépôt public.

---

## 6. Gestion mDNS

Le projet utilise le service mDNS pour accéder à l'ESP32 sans connaître son adresse IP.

Configuration :

```text
Hostname : ESP32-SCANNER
Adresse  : http://ESP32-SCANNER.local
Port     : 80
```

### Gestion automatique

- Démarrage mDNS après connexion Wi-Fi.
- Arrêt propre du service en cas de déconnexion.
- Redémarrage automatique après reconnexion.
- Publication du service HTTP.

La résolution mDNS dépend de la compatibilité du système client et du réseau local.

---

## 7. Serveur Web et interface

Le serveur HTTP est hébergé directement sur l'ESP32.

L'interface est composée de trois ressources intégrées au firmware :

- HTML : structure de la page.
- CSS : présentation graphique.
- JavaScript : interactions et affichage des résultats.

Aucun serveur Web externe n'est nécessaire.

### Accès à l'interface

Depuis un appareil connecté au même réseau local :

```text
http://ESP32-SCANNER.local
```

Ou directement :

```text
http://ADRESSE_IP_DE_L_ESP32
```

L'adresse IP est attribuée par le routeur DHCP.

### Fonctionnalités de l'interface

**Informations réseau :**
- SSID du réseau connecté.
- Adresse IP de l'ESP32.
- État du scanner.

**Scanner Wi-Fi :**
- SSID.
- BSSID.
- Puissance du signal RSSI.
- Canal.
- Type de sécurité.

**Scanner Bluetooth BLE :**
- Nom du périphérique.
- Adresse MAC.
- Puissance du signal RSSI.

Les scans sont déclenchés depuis les boutons de l'interface.

---

## 8. API HTTP

Le serveur expose trois routes HTTP.

| Méthode | Endpoint | Fonction |
|---|---|---|
| GET | `/` | Interface Web |
| GET | `/api/wifi` | Scan des réseaux Wi-Fi |
| GET | `/api/ble` | Scan des périphériques BLE |

Les résultats des scanners sont retournés au format JSON.

### Exemple Wi-Fi

```json
{
  "count": 1,
  "networks": [
    {
      "ssid": "NETWORK_NAME",
      "bssid": "AA:BB:CC:DD:EE:FF",
      "rssi": -55,
      "channel": 6,
      "security": "WPA2"
    }
  ]
}
```

### Exemple BLE

```json
{
  "count": 1,
  "devices": [
    {
      "name": "Bluetooth Device",
      "mac": "AA:BB:CC:DD:EE:FF",
      "rssi": -65
    }
  ]
}
```

---

## 9. Compilation et téléversement

### Arduino IDE

1. Installer le support ESP32.
2. Sélectionner `ESP32 Dev Module`.
3. Ouvrir `ESP32_SCANNER_Wifi_Bluetooth.ino`.
4. Vérifier `Config.h`.
5. Configurer la partition Flash.
6. Compiler.
7. Connecter l'ESP32 en USB.
8. Sélectionner le port série.
9. Téléverser le firmware.

### Arduino CLI

Identifier les cartes :

```bash
arduino-cli board list
```

Compiler :

```bash
arduino-cli compile \
  --fqbn esp32:esp32:esp32 \
  .
```

Téléverser :

```bash
arduino-cli upload \
  -p /dev/ttyUSB0 \
  --fqbn esp32:esp32:esp32 \
  .
```

Moniteur série :

```bash
arduino-cli monitor \
  -p /dev/ttyUSB0 \
  -c baudrate=115200
```

Adapter le port série selon la carte utilisée.

---

## 10. Diagnostic

### Vérifier le port série

```bash
ls /dev/ttyUSB*
```

ou :

```bash
ls /dev/ttyACM*
```

### Permissions série

```bash
sudo usermod -aG dialout $USER
```

Une reconnexion de session peut être nécessaire.

### Vérifier le core ESP32

```bash
arduino-cli core list
```

### Vérifier les bibliothèques

```bash
arduino-cli lib list
```

### Vérifier la connectivité réseau

```bash
ping ESP32-SCANNER.local
```

Ou :

```bash
ping ADRESSE_IP_DE_L_ESP32
```

### Tester le serveur HTTP

```bash
curl http://ESP32-SCANNER.local/
```

### Tester les API

```bash
curl http://ESP32-SCANNER.local/api/wifi
```

```bash
curl http://ESP32-SCANNER.local/api/ble
```

---

## 11. Gestion de la mémoire

Les ressources HTML, CSS et JavaScript sont intégrées directement dans le firmware sous forme de fichiers d'en-tête C++.

Cette architecture permet de disposer d'un système autonome.

Les principales contraintes concernent :

- La taille du firmware en Flash.
- Les allocations dynamiques.
- Les chaînes de caractères.
- La taille des réponses JSON.
- Les résultats des scans Wi-Fi et BLE.

Une compilation dépassant la capacité de la partition sélectionnée doit être corrigée avant le téléversement.

---

## 12. Limites connues

### Wi-Fi

Le scanner détecte les points d'accès Wi-Fi environnants.

Il fournit notamment :
- SSID.
- BSSID.
- RSSI.
- Canal.
- Sécurité.

Il ne permet pas de connaître la liste des appareils connectés aux routeurs détectés.

### Bluetooth

Le scanner utilise Bluetooth Low Energy.

Il détecte les appareils émettant des annonces BLE pendant la fenêtre de scan.

Il ne réalise pas de scan Bluetooth Classic.

Tous les périphériques présents ne sont donc pas nécessairement détectés.

### Réseau

L'accès à l'interface dépend :
- De la connexion Wi-Fi de l'ESP32.
- Du réseau local.
- De la configuration DHCP.
- De la résolution mDNS si cette dernière est utilisée.

---

## 13. Sécurité

Quelques recommandations :

- Utiliser des mots de passe Wi-Fi personnels et sécurisés.
- Ne jamais publier les identifiants dans GitHub.
- Ne pas exposer le serveur HTTP directement sur Internet.
- Limiter l'accès au réseau local.
- Respecter la réglementation locale concernant les fréquences radio.
- Respecter la vie privée des appareils détectés.

---

## 14. Évolutions possibles

- Historique des réseaux détectés.
- Export JSON / CSV.
- Filtrage des résultats.
- Tri par puissance du signal.
- Graphiques RSSI.
- Statistiques de détection.
- Optimisation de la mémoire Flash.
- Amélioration de l'interface Web.
- Surveillance de l'état du réseau.

---

## 15. Licence

Projet personnel à vocation expérimentale, éducative et technique.

---

**Projet :** ESP32_SCANNER_Wifi_Bluetooth  
**Développeur :** 3x0c3t  
**Plateforme :** ESP32 DevKit V1 / ESP-WROOM-32  
**Framework :** Arduino  
**Langages :** C++ / HTML / CSS / JavaScript  

**GitHub :** https://github.com/3x0c3t/ESP32_SCANNER_Wifi_Bluetooth