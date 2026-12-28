// Instellingen zonder geheimen. Wifi en logins staan in geheim.h.
//
// Het bordje bewaart ze zodra je via USB uploadt. Een update van GitHub verandert ze niet:
// wijzig je hier iets, upload dan 1 keer via USB.
#pragma once

// ============================================================
// ALGEMEEN - in elk P2000-project hetzelfde, zie docs/verbinding.md
// ============================================================

#define UPDATE_AAN    1      // 1 = bij het starten en als de wifi terugkomt een nieuwe versie ophalen
#define MQTT_LOG      1      // 1 = logboek ook via MQTT (esp/status/<APPARAAT>), 0 = alleen USB
#define NTFY_AAN      1      // 1 = ook via ntfy ontvangen, 0 = alleen MQTT
#define MAX_OUD_SEC   300    // melding die later dan dit binnenkomt overslaan, in seconden

// ---------- Lichtsensor ----------
#define LICHTSENSOR   1      // 1 = in het donker uit, 0 = altijd aan
#define LDR_LICHT     800    // daarboven is het licht (0..4095). Meten: opdracht "ldr"
#define LDR_DONKER    500    // daaronder is het donker (lager dan LDR_LICHT)
#define DONKER_SEC    30     // zo lang donker voordat hij uitgaat

// ---------- Schermen ----------
// Beide op pin 5 en 6 en ze werken tegelijk. Zit er geen, dan merkt hij dat zelf.
#define SCHERM        1      // SDA op 5, SCL op 6: 0 = geen, 1 = schermpje van de C3 (0,42 inch), 2 = 0,96 inch (SSD1306), 3 = 1,3 inch (SH1106)
#define SCHERM_EXTERN 2      // gekruist, SCL op 5, SDA op 6: 0 = geen, 2 = 0,96 inch (SSD1306), 3 = 1,3 inch (SH1106)

// ============================================================
// PRODUCT - alleen voor dit project, zie docs/product.md
// ============================================================

// ---------- Print ----------
// De pinnen van de MAX7219 zijn op de print anders dan bij zelf bedraden.
#define ZELF_BEDRAAD     1   // 0 = print v1.0 van 100 x 60 mm (DIN op 21, CS op 2), 1 = zelf bedraad of een eerdere print (DIN op 0, CS op 7)

// ---------- Lichtkrant ----------
// Aantal blokjes van 8x8 leds. Een strip van 4-in-1 telt als 4,
// dus 1 strip = 4, 2 strips = 8, 3 strips = 12. Controleren: opdracht "matrix".
#define MATRIX_MODULES   12
#define MATRIX_OMGEKEERD 0   // 1 = lichtkrant hangt op zijn kop: beeld 180 graden draaien
#define MATRIX_KLOK      1   // 1 = klok op de laatste 4 blokjes als er geen melding loopt, 0 = geen klok
#define MATRIX_SCROLL_MS 40  // snelheid: ms per kolom, lager = sneller (25 = vlot, 40 = rustig)
#define MATRIX_HELDER    2   // helderheid 0 (zwak) tot en met 15 (fel). Feller = meer stroom
#define MELDING_HERHALEN 1   // 1 = melding blijft rondlopen, 0 = 1 keer voorbij
#define MELDING_MINUTEN  1   // zo lang loopt een melding rond, daarna weer de klok. 0 = blijven lopen

// ---------- IN/UIT 1 en 2 (pin 7 en pin 0), alleen met de print ----------
// Uitgang: 0 = alleen met de opdracht uit1 / uit2, 1 = bij elke melding, 2 = alleen bij een melding met voorrang
//          Voor een relais- of MOSFET-module die "hoog-actief" is en 3,3V begrijpt.
// Ingang:  3 = knop (tussen de pin en 3V3) of sensor met 3,3V-signaal. NOOIT 5V op de pin.
//          De stand gaat naar MQTT: esp/status/<APPARAAT>/in1 en /in2, "aan" of "uit".
#define INUIT_1          1
#define INUIT_2          2
#define UITGANG_SECONDEN 15  // zo lang gaan de uitgangen aan
