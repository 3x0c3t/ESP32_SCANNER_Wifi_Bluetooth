#pragma once

// Initialise le serveur HTTP et ses routes.
void initWebServer();

// À appeler régulièrement dans loop().
void handleWebServerClient();
