#pragma once

#include <Arduino.h>

// Effectue un scan des points d'accès Wi-Fi visibles.
// Retourne un document JSON prêt à être envoyé au navigateur.
String scanWifiNetworks();
