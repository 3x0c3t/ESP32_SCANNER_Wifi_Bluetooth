# ESP32_SCANNER_Wifi_Bluetooth

Scanner Wi-Fi et Bluetooth Low Energy (BLE) avec interface Web embarquée sur ESP32.

Projet Arduino destiné aux cartes ESP32 DevKit V1 / ESP-WROOM-32.

L'objectif est de détecter les réseaux Wi-Fi environnants et les appareils Bluetooth BLE, puis de présenter les résultats dans une interface Web accessible depuis un navigateur.

---

## 1. Matériel

| Élément | Configuration |
|---|---|
| Carte | ESP32 DevKit V1 |
| Microcontrôleur | ESP-WROOM-32 |
| Processeur | Dual-Core Xtensa LX6 |
| Wi-Fi | 2.4 GHz 802.11 b/g/n |
| Bluetooth | Bluetooth Classic + BLE (selon firmware) |
| Flash | 4 MB |
| RAM | 520 KB SRAM |

### Carte Arduino IDE

- Board : ESP32 Dev Module
- Flash Size : 4MB
- Partition Scheme : configuration adaptée à la taille du firmware
- Upload Speed : 460800 ou 921600 selon stabilité
- CPU Frequency : 240 MHz
- Core Debug Level : None

---

## 2. Environnement logiciel

| Logiciel | Configuration |
|---|---|
| OS de développement | Ubuntu Linux |
| IDE | Arduino IDE / Arduino CLI |
| Framework | Arduino |
| ESP32 Core | 2.0.17 (référence de configuration) |
| Langage | C++ |
| Interface Web | HTML / CSS / JavaScript |
| Serveur | WebServer ESP32 |

La compilation doit être vérifiée avec la version exacte du core ESP32 utilisée.

---

## 3. Structure du projet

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
| `.ino` | Point d'entrée du programme |
| `Config.h` | Paramètres généraux |
| `WifiScanner.h/.cpp` | Gestion du scan Wi-Fi |
| `BleScanner.h/.cpp` | Gestion du scan BLE |
| `WebServerManager.h/.cpp` | Serveur HTTP et API |
| `WebPage.h` | Assemblage des ressources Web |
| `HTML.h` | Structure HTML |
| `CSS.h` | Mise en forme CSS |
| `JS.h` | Interactions et actualisation des données |

---

## 4. Fonctionnalités

### Wi-Fi Scanner

- Détection des réseaux Wi-Fi environnants.
- Récupération des SSID.
- Affichage des adresses MAC (BSSID).
- Récupération de la puissance du signal RSSI.
- Identification du canal Wi-Fi.
- Identification du type de sécurité lorsqu'il est disponible.

### Bluetooth Low Energy Scanner

- Détection des annonces BLE.
- Récupération des adresses des périphériques.
- Affichage des noms annoncés lorsqu'ils sont disponibles.
- Mesure de la puissance du signal RSSI.
- Affichage des appareils détectés pendant la fenêtre de scan.

### Interface Web

- Interface accessible depuis un navigateur.
- Affichage des résultats Wi-Fi.
- Affichage des résultats BLE.
- Communication avec l'ESP32 par API HTTP.
- Actualisation des informations via JavaScript.

---

## 5. Configuration Wi-Fi

L'ESP32 fonctionne en mode point d'accès Wi-Fi (Access Point).

| Paramètre | Valeur |
|---|---|
| SSID | ESP32_SCANNER |
| Mot de passe | Scanner123 |
| Adresse IP | 192.168.4.1 |
| Mode | Access Point |

### Connexion

1. Alimenter l'ESP32.
2. Rechercher le réseau `ESP32_SCANNER`.
3. Se connecter avec le mot de passe `Scanner123`.
4. Ouvrir un navigateur.
5. Accéder à :

```text
http://192.168.4.1
```

---

## 6. API HTTP

Le serveur Web expose les endpoints suivants :

| Méthode | Endpoint | Description |
|---|---|---|
| GET | `/` | Interface Web |
| GET | `/api/wifi` | Résultats du scan Wi-Fi |
| GET | `/api/ble` | Résultats du scan BLE |

Les endpoints API retournent les données au format JSON.

---

## 7. Compilation et téléversement

### Arduino IDE

1. Installer le support ESP32.
2. Sélectionner `ESP32 Dev Module`.
3. Ouvrir `ESP32_SCANNER_Wifi_Bluetooth.ino`.
4. Vérifier les paramètres de compilation.
5. Compiler.
6. Connecter la carte en USB.
7. Sélectionner le port série.
8. Téléverser le programme.

### Arduino CLI

Identifier les cartes connectées :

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

Adapter le port série selon la carte détectée.

---

## 8. Gestion de la mémoire

L'ESP32 dispose de ressources limitées.

Les ressources HTML, CSS et JavaScript sont intégrées directement au firmware sous forme de fichiers d'en-tête C++.

Cette architecture permet de distribuer un firmware autonome sans serveur externe.

### Optimisations recommandées

- Éviter les copies inutiles de chaînes `String`.
- Limiter les allocations dynamiques.
- Utiliser des chaînes constantes lorsque possible.
- Limiter la taille des réponses JSON.
- Éviter les tableaux de résultats surdimensionnés.
- Réduire la taille des ressources HTML, CSS et JavaScript.
- Éviter les bibliothèques inutilisées.

### Vérification de la mémoire

Arduino IDE affiche les informations suivantes après compilation :

- Taille du programme (Flash).
- Utilisation de la mémoire globale (RAM).
- Mémoire restante pour les variables locales.

Une compilation dépassant la limite de la partition sélectionnée doit être corrigée avant téléversement.

---

## 9. Diagnostic

### Vérifier la connexion série

```bash
ls /dev/ttyUSB*
```

ou :

```bash
ls /dev/ttyACM*
```

### Ajouter les permissions série

```bash
sudo usermod -aG dialout $USER
```

Une déconnexion/reconnexion de session peut être nécessaire.

### Vérifier les cartes ESP32 installées

```bash
arduino-cli core list
```

### Vérifier les bibliothèques

```bash
arduino-cli lib list
```

### Compiler en mode détaillé

```bash
arduino-cli compile \
  --verbose \
  --fqbn esp32:esp32:esp32 \
  .
```

---

## 10. Limites connues

### Wi-Fi

Le scanner détecte les points d'accès qui émettent des trames de gestion.

Il ne permet pas de connaître la liste des clients connectés à ces points d'accès.

### Bluetooth

Le scanner utilise Bluetooth Low Energy (BLE).

Il ne réalise pas de scan Bluetooth Classic.

Les résultats dépendent des annonces reçues pendant la fenêtre de scan.

Tous les appareils présents ne sont donc pas nécessairement détectés.

### Matériel

Les performances dépendent notamment :

- De la version du framework ESP32.
- De la mémoire disponible.
- De la qualité de l'alimentation.
- Des conditions radio environnantes.

---

## 11. Sécurité

Le point d'accès Wi-Fi utilise actuellement des identifiants définis dans la configuration du firmware.

Pour une utilisation hors environnement de test :

- Modifier le mot de passe par défaut.
- Ne pas exposer le serveur HTTP directement sur Internet.
- Limiter l'accès physique à la carte.
- Respecter la réglementation locale concernant l'utilisation des fréquences radio.

Les informations détectées doivent être utilisées dans un cadre légal et respectueux de la vie privée.

---

## 12. Évolutions possibles

- Historique des réseaux détectés.
- Export des résultats JSON ou CSV.
- Filtrage par puissance du signal.
- Tri des réseaux Wi-Fi.
- Filtrage des appareils BLE.
- Affichage graphique des niveaux RSSI.
- Optimisation de la mémoire Flash.
- Amélioration de l'interface Web.
- Ajout de statistiques en temps réel.

---

## 13. Licence

Projet personnel à vocation expérimentale, éducative et technique.

---

**Projet :** ESP32_SCANNER_Wifi_Bluetooth  
**Plateforme :** ESP32 DevKit V1 / ESP-WROOM-32  
**Développement :** Arduino / C++  
**Interface :** HTML / CSS / JavaScript
