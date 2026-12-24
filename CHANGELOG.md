# Changelog

## 1.0.0 - 24 december 2026

Eerste versie.

- Laat P2000-meldingen van de Pi zien op MAX7219-modules en het OLED, met leds en een relais.
- Ontvangt via MQTT en ntfy tegelijk. De eerste telt.
- De Pi bepaalt per soort melding wat er gebeurt: voorrang, relais, herhalen, helderheid, nacht, stil en led-indicatie.
- Haalt zelf een nieuwe versie op van GitHub en laat dat zien op het OLED en de lichtkrant. Werkt die niet, dan komt de vorige terug.
- Wifi en logins staan apart in `geheim.h`. Het bordje bewaart zijn instellingen, een update verandert ze niet.
- Herstart zelf als hij vastloopt of een uur geen verbinding heeft. Te oude meldingen slaat hij over.
- Print v3, 3D-geprinte lijst en kastje.
