# Changelog

## 1.0.1 - 28 december 2026

- Werkt met print v1.0 en v1.1. Kies met `PRINT_VERSIE` in `config.h`: `10` voor v1.0 of zelf bedraad, `11` voor v1.1. Een bordje dat nog niets bewaard heeft, blijft op `10`. Dit komt niet vanzelf op bordjes die al 1.0.1 hebben: upload daarvoor via USB.
- Op print v1.1 werken `IN/UIT 1` en `IN/UIT 2`, met dezelfde instellingen als bij Lichtkrant Groot.
- Print v1.1, in de map `print-v1.1`: 100 × 60 mm, met de schroefgaten op dezelfde plek als bij de andere projecten. De 5V- en GND-strip zijn weg, er zijn 2 soldeereilanden voor de voeding. Er past nu ook een Super Mini op. Er staat meer uitleg op, zoals MQTT en NTFY bij de leds. Print v1.0.1 is vervallen, bestel die niet.
- De blauwe led op het bordje doet nu precies hetzelfde als LED 1: aan bij verbinding met MQTT, knipperen zonder wifi en stroboscoop bij een bericht. Zo zie je de status ook als de ESP los draait.

## 1.0.0 - 24 december 2026

Eerste versie.

- Laat P2000-meldingen van de Pi zien op MAX7219-modules en het OLED, met leds en een relais.
- Ontvangt via MQTT en ntfy tegelijk. De eerste telt.
- De Pi bepaalt per soort melding wat er gebeurt: voorrang, relais, herhalen, helderheid, nacht, stil en led-indicatie.
- Gebruikt van de Pi alleen `P2000/melding` en `P2000/status`.
- Haalt zelf een nieuwe versie op van GitHub en laat dat zien op het OLED en de lichtkrant. Werkt die niet, dan komt de vorige terug.
- Stuurt zijn status en logboek samen naar `esp/status/<APPARAAT>`.
- Wifi en logins staan apart in `geheim.h`. Het bordje bewaart zijn instellingen, een update verandert ze niet.
- Herstart zelf als hij vastloopt of een uur geen verbinding heeft. Te oude meldingen slaat hij over.
- Extern scherm (0,96 of 1,3 inch) op dezelfde pinnen als het schermpje van de C3, met draden of direct op de print. Een scherm van 0,96 inch valt helemaal binnen de print. Allebei tegelijk kan ook.
- Print v1.0, 3D-geprinte lijst en kastje.
