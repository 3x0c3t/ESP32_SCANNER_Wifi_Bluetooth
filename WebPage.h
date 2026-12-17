#pragma once

#include <Arduino.h>
#include "HTML.h"
#include "CSS.h"
#include "JS.h"

// Assemble la page complète à la demande.
// Les trois ressources restent séparées dans leurs fichiers respectifs.
inline String buildWebPage() {
  String page;
  page.reserve(
    strlen(HTML_CONTENT) +
    strlen(CSS_CONTENT) +
    strlen(JS_CONTENT) + 64
  );

  page += HTML_CONTENT;
  page.replace("</head>", String("<style>") + CSS_CONTENT + "</style></head>");
  page.replace("</body>", String("<script>") + JS_CONTENT + "</script></body>");

  return page;
}
