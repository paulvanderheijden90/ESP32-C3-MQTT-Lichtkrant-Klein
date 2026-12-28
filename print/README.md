# Print v1.1

Print voor de ESP32-C3, de levelshifter, het relais en alle aansluitingen.

100 × 60 mm, 2 lagen. Alle P2000-prints hebben deze maat, met de schroefgaten op dezelfde plek: 92 × 52 mm hart op hart, 4 mm van de rand. De schakeling is gelijk aan print v1.1 van Lichtkrant Groot, alleen de opdruk is anders.

![Aansluitschema](P2000ESP-print-v1.1-aansluitschema.png)

> **Geen 230V aansluiten.** Het relais op deze print is voor maximaal 30V en 5A.

> **Nog niet gemaakt en getest.** Met de computer gecontroleerd: geen open verbindingen of kortsluitingen, en de schakeling is nagelopen. Print eerst `P2000ESP-print-v1.1-ware-grootte.pdf` op 100% en leg je onderdelen erop. Bestel daarna het kleinste aantal.

## Eerst instellen

Zet `PRINT_VERSIE` op `11` in `config.h` en upload 1 keer via USB. De opdracht `info` laat daarna `print v1.1` zien. Het bordje onthoudt dit, ook na een update. Zonder deze instelling blijft de lichtkrant donker.

## Bestanden

| Bestand | Waarvoor |
| --- | --- |
| `P2000ESP-print-v1.1-gerber.zip` | bestellen bij bijvoorbeeld JLCPCB |
| `P2000ESP-print-v1.1.kicad_pcb` | ontwerp (KiCad), ook om te bestellen bij Aisler |
| `P2000ESP-print-v1.1-ware-grootte.pdf` | op papier printen om te passen, vóór je bestelt |
| `P2000ESP-print-v1.1-aansluitschema.pdf` | aansluitschema om te printen |
| `P2000ESP-print-v1.1.png` | voor- en achterkant |

De pdf op ware grootte heeft nog niet alle opdruk. De maten en plekken kloppen.

## Bestellen

Upload `P2000ESP-print-v1.1-gerber.zip`: 2 lagen, 100 × 60 mm, 1,6 mm dik, 1 oz koper, HASL loodvrij. Bij Aisler kan ook het `.kicad_pcb`-bestand.

Onderdelen: zie de [bestellijst van Lichtkrant Groot](https://github.com/paulvanderheijden90/ESP32-C3-MQTT-Lichtkrant-Groot/blob/main/print/BESTELLIJST.md), die zijn gelijk.

## Welke ESP

De voetjes voor de twee bordjes liggen over elkaar, dus er past er maar **één**. Zet hem met de USB naar de rand. Soldeer alleen de twee voetjes die je nodig hebt.

| Plek | Bordje | Voetjes | Rijen uit elkaar | Linksboven, naast de USB | Rechtsboven |
| --- | --- | --- | --- | --- | --- |
| A | ESP32-C3 met 0,42" OLED | J1 en J2 | 17,78 mm | `5V` | `10` |
| B | ESP32-C3 Super Mini / Mini V1 | J12 en J13 | 15,24 mm | `5` | `5V` |

Zo kijk je: chip naar je toe, USB naar boven. **Vergelijk vóór het solderen alle cijfers op je bordje met die op de print.** Een C3 zonder scherm is vaak een Super Mini en hoort dan op plek B. Klopt de volgorde met geen van beide, gebruik dat bordje dan niet.

Sommige Super Mini's hebben een kleurenled op pin 8 of pin 10. Op pin 8 laat hij de status niet zien en flitst hij niet mee bij een melding, op pin 10 (het relais) kan hij willekeurig oplichten. Dat is niet erg.

## Aansluiten

| Plek op de print | Wat |
| --- | --- |
| Eilanden `+5V` en `GND` | voeding van de print, zie [Voeding](#voeding) |
| `MAX7219` | GND, DIN, CS en CLK naar de DIN-kant van module 1 |
| `SCHERM` | extern scherm, zie [Extern scherm](#extern-scherm) |
| `IN/UIT 1` | 5V, GND, pin 7 en 3,3V |
| `IN/UIT 2` | 5V, GND, pin 0 en 3,3V |
| `LED 1`, `LED 2` | `LED 1` = MQTT, `LED 2` = ntfy. Leds, zonder extra weerstand. Lange poot aan de + |
| `LDR` | lichtsensor, maakt niet uit hoe om |
| `COM` en `NO` | lamp of zoemer die aangaat bij een melding |
| `EXTRA PINNEN` | 0, 5, 6, 7, 8 en 9, elk met 3,3V, GND en 5V. **Nooit 5V op de IO-rij** |

**Jumper JP1** geeft de ESP 5V van de voeding. Haal hem eraf voordat je de USB-kabel insteekt.

Pin 0 en 7 zijn ook van IN/UIT 2 en 1, pin 5 en 6 van het scherm. Pin 8 is de led op het bordje en pin 9 de BOOT-knop. Sluit dus niet twee dingen op dezelfde pin aan.

### Voeding

- Eilanden `+5V` en `GND`: voeding van de print, draad van 0,75 mm² of dikker. Er zit geen beveiliging tegen omdraaien op.
- Elke MAX-module krijgt een eigen paar draden naar de verdeelklemmen bij de voeding: 1 klem voor +5V, 1 voor GND.
- Zet een zekering van 2 A in de rode draad naar de print, vlak bij de verdeelklem. Neem samen maximaal 1 A uit de 5V-pinnen.
- Sluit GND op `MAX7219` altijd aan, maar de dikke GND-draad van de voeding eerst. Anders loopt de stroom van de leds door de dunne draad.
- Gebruik één voeding voor alles, zodat print en leds tegelijk aan en uit gaan.

### IN/UIT 1 en 2

In `config.h` kies je per aansluiting met `INUIT_1` en `INUIT_2` of het een uitgang of een ingang is. De print blijft hetzelfde.

| Gebruik | Aansluiten |
| --- | --- |
| **Uitgang** (`0`, `1` of `2`) | module met VCC op `5V`, GND op `GND` en het signaal op de pin (`7` of `0`). Kies een module die **hoog-actief** is en op 3,3V schakelt |
| **Ingang met knop** (`3`) | knop tussen de pin en `3V3` |
| **Ingang met sensor** (`3`) | sensor op `3V3` of `5V` en `GND`, het signaal op de pin. Het signaal mag maximaal **3,3V** zijn |

**Zet nooit 5V op de pin**, dan kan de ESP stukgaan. De pin kan geen lamp of relaisspoel rechtstreeks aansturen. Neem samen maximaal ongeveer 1 A uit de 5V-pinnen en 0,1 A uit de 3,3V-pinnen: die 3,3V komt van het ESP-bordje.

## Extern scherm

Een scherm van 0,96 inch (SSD1306, 4 pinnen, I²C) past direct op `SCHERM` en **valt helemaal binnen de print**. De 4 witte hoekjes geven de plek aan (27,3 × 27,8 mm). Het hangt boven lage onderdelen, los van de C3 en de andere modules.

> **Op je scherm moet van links naar rechts `GND VCC SCL SDA` staan.** Staat er iets anders, gebruik dan draden en verbind naam met naam. Anders zijn plus en min omgedraaid en gaat het scherm stuk.

1. Soldeer een female header van 4 pinnen op `SCHERM`.
2. Laat Q1 en Q2 hoogstens 8 mm boven de print uitsteken: ze zitten onder het scherm.
3. Steek het scherm erop, met de pinnen boven. Ondersteun de onderkant met een stukje schuim of dubbelzijdig tape, zodat het geen soldeerpunten raakt.

- Het gebruikt pin 5 en 6, dezelfde als het schermpje van de C3. Je offert dus geen pinnen op. Het bordje ziet zelf welk scherm erop zit, en allebei tegelijk kan ook.
- **Een ander scherm, bijvoorbeeld 1,3 inch (SH1106):** past niet direct op de print. Verbind het met draden van hoogstens ongeveer 20 cm en zet `SCHERM_EXTERN` op `3` in `config.h`.
- **Zelf bedraden, bijvoorbeeld op `EXTRA PINNEN`:** `SCL` van het scherm op pin **5** en `SDA` op pin **6**. Dat is gekruist ten opzichte van het schermpje van de C3, en daardoor storen ze elkaar niet.
- De kastjes hebben geen venster voor een extern scherm.

## Waarom deze onderdelen

- **U1 (74AHCT125)**: de ESP geeft 3,3V, de MAX7219-modules willen minstens 3,5V zien. U1 maakt er 5V van.
- **R11, R12, R13 (100 Ω)**: dempen storing op de draden naar de modules.
- **R8 (10k)**: laat de ESP goed opstarten (pin 2).
- **R9 (10k)**: houdt de klok stil tijdens het opstarten.
- **R14, R15 (1k)**: begrenzen de stroom bij IN/UIT 1 en 2. **R16, R17 (10k)** houden de pin laag: een uitgang blijft uit tijdens het opstarten en een ingang zonder signaal is uit.
- **C3 (100 nF)**: vlak bij U1.

## Solderen

Ga uit van de opdruk op de print. Werk van laag naar hoog:

1. Weerstanden: R1 R2 = 220, R4 = 4k7, R6 R14 R15 = 1k, R11 R12 R13 = 100, R3 R5 R7 R8 R9 R16 R17 = 10k.
2. D1 (1N5819) en D2 (1N4007): streep aan de kant van de `K`.
3. IC-voet U1: **inkeping naar boven**, naar de USB-kant. De chip pas als laatste erin.
4. C2 en C3 (100 nF): maakt niet uit hoe om.
5. Q1 (BC557) en Q2 (SS8050): platte kant zoals getekend, hoogstens 8 mm hoog.
6. Pinnen, voetjes voor 1 ESP, relais K1 en schroefklem J4 (openingen naar de rand).
7. C1 (1000 µF): lange poot bij de `+`.
8. Meet tussen `+5V` en `GND`: geen blijvende piep. ESP en U1 zijn er dan nog uit.
