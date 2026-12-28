/*
  Lichtkrant Klein: P2000-melder voor ESP32-C3 met MAX7219-modules

  Krijgt de meldingen van de Raspberry Pi (Rpi-P2000-home) via MQTT en ntfy tegelijk; de eerste
  telt. Zet ze op de lichtkrant en het OLED, laat de leds flitsen en schakelt het relais.
  Haalt bij elke start en als de wifi terugkomt zelf een nieuwe versie op van GitHub.

  algemeen.h    wifi, MQTT, ntfy, logboek, lichtsensor, leds en opdrachten   gelijk in alle projecten
  bijwerken.h   nieuwe versie ophalen                                        gelijk in alle projecten
  lichtkrant.h  meldingen, wachtrij, klok, OLED en relais                    gelijk bij Klein en Groot
  dit bestand   alleen de MAX7219-modules

  Bordjes: ESP32-C3 met 0,42" OLED, op print v1.1 ook ESP32-C3 Super Mini.
  Print v1.0 en v1.1 hebben andere pinnen, zie PRINT_VERSIE in config.h.
  Bibliotheken: MD_MAX72XX, WebSockets (Links2004), ArduinoJson 7, U8g2, PubSubClient
  Wifi en logins: geheim.h. De rest: config.h. Uitleg: docs/
*/

#define PROJECT     "Lichtkrant Klein"
#define VERSIE      "1.0.2"       // hoger maken = alle bordjes halen hem op
#define UPDATE_REPO "ESP32-C3-MQTT-Lichtkrant-Klein"

#include <MD_MAX72xx.h>
#include <SPI.h>
// IN/UIT 1 en 2 zitten alleen op print v1.1. Op v1.0 zijn pin 7 en 0 van de MAX7219-modules.
// Bij het compileren (#if) telt printVersie als 0, dus de code zit er altijd in. Het bordje kijkt
// daarna zelf naar zijn bewaarde printversie.
extern int printVersie;
#define HEEFT_INUIT (printVersie != 10)
#include "algemeen.h"

#define KRANT_BLOK  8            // een blokje is 8 x 8
#define KRANT_RIJEN 8
#define KRANT_KLOK  4            // klok op de laatste 4 blokjes
#define KRANT_MAX   (32 * 8)

GETAL(printVersie, PRINT_VERSIE, 10, 11)   // standaard 10: na een update blijft een oude print werken
GETAL(modules,    MATRIX_MODULES,   4, 32)
GETAL(omgekeerd,  MATRIX_OMGEKEERD, 0, 1)
GETAL(klokAan,    MATRIX_KLOK,      0, 1)
GETAL(scrollMs,   MATRIX_SCROLL_MS, 10, 200)
GETAL(helder,     MATRIX_HELDER,    0, 15)
GETAL(herhalen,   MELDING_HERHALEN, 0, 1)
GETAL(minuten,    MELDING_MINUTEN,  0, 60)
const int naad = 0;              // geen ruimte tussen de blokjes

#include "lichtkrant.h"

const int PIN_CLK = 4;           // DIN en CS hangen af van de print, zie setup()
MD_MAX72XX* mx = nullptr;        // pas in setup(): dan is het aantal modules bekend
int helderNu = 2;                // 0 tot en met 15

int krantLetter(uint8_t c, uint8_t* k) { return mx->getChar(c, 8, k); }

void krantUit(const uint8_t* b) {
  mx->control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  for (int x = 0; x < kolommen; x++) mx->setColumn(kolommen - 1 - x, b[x]);
  mx->control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

// Alle registers elke 5 s opnieuw zetten: nodig als de 5V van de modules pas later aangaat of als
// een storing, zoals het schakelen van het relais, een module heeft verstoord.
void krantAan(bool aan) {
  static uint32_t vorige = 0;
  static int stond = -1;
  if (aan == stond && millis() - vorige < 5000) return;
  stond = aan;
  vorige = millis();
  mx->control(MD_MAX72XX::TEST, MD_MAX72XX::OFF);
  mx->control(MD_MAX72XX::DECODE, MD_MAX72XX::OFF);
  mx->control(MD_MAX72XX::SCANLIMIT, 7);
  mx->control(MD_MAX72XX::INTENSITY, helderNu);
  mx->control(MD_MAX72XX::SHUTDOWN, aan ? MD_MAX72XX::OFF : MD_MAX72XX::ON);
}

void krantHelder(int stand) {      // 1..10 van de Pi omrekenen naar 0..15 van de MAX7219
  helderNu = stand ? map(stand, 1, 10, 0, 15) : helder;
  mx->control(MD_MAX72XX::INTENSITY, helderNu);
}

bool krantOpdracht(const String&, const String&) { return false; }
void krantInfo() { logf("INFO", "print v%d.%d", printVersie / 10, printVersie % 10); }

void setup() {
  lichtkrantPinnen();
  helderNu = helder;
  algemeenMonitor();
  const bool v11 = printVersie == 11;
  const int pinData = v11 ? 21 : 0, pinCs = v11 ? 2 : 7;
  mx = new MD_MAX72XX(MD_MAX72XX::FC16_HW, pinData, PIN_CLK, pinCs, modules);
  if (!mx->begin()) logf("START", "FOUT: te weinig geheugen voor %d modules", modules);
  krantAan(true);
  mx->clear();
  lichtkrantStart();
}

void loop() { lichtkrantLoop(); }
