# Print v1.1

100 × 60 mm, 2 lagen. Alle P2000-prints hebben deze maat, met de schroefgaten op dezelfde plek: 92 × 52 mm hart op hart, 4 mm van de rand. De schakeling is gelijk aan print v1.1 van Lichtkrant Groot, alleen de opdruk is anders.

![Aansluitschema](P2000ESP-print-v1.1-aansluitschema.png)

> **Geen 230V aansluiten.** Het relais op deze print is voor maximaal 30V en 5A.

> **Nog niet gemaakt en getest.** Met de computer gecontroleerd: geen open verbindingen of kortsluitingen, en de schakeling is nagelopen. Print eerst `P2000ESP-print-v1.1-ware-grootte.pdf` op 100% en leg je onderdelen erop. Bestel daarna het kleinste aantal.

## Anders dan v1.0

> **Zet `PRINT_VERSIE` op `11` in `config.h`** en upload 1 keer via USB, met de nieuwste code van GitHub. De opdracht `info` laat daarna `print v1.1` zien. De MAX-modules zitten op andere pinnen dan bij v1.0. Het bordje onthoudt dit, ook na een update.

- Op de print staat nu meer uitleg: MQTT en NTFY bij de leds, en op de achterkant wat de leds en aansluitingen doen.
- 100 × 60 mm in plaats van 100 × 72 mm. De 5V- en GND-strip zijn weg: de MAX-modules krijgen 5V direct van de voeding.
- Er past nu ook een Super Mini op (plek B, J12 en J13), naast de C3 met OLED (plek A, J1 en J2). Er past er maar 1 tegelijk.
- `IN/UIT 1` (pin 7) en `IN/UIT 2` (pin 0) zijn toegevoegd.
- `DIN` ging van pin 0 naar 21 en `CS` van pin 7 naar 2. `CLK` blijft pin 4.
- Levelshifter U1 maakt van de signalen naar de MAX-modules 5V.
- Q2 is getekend voor de SS8050: gewoon solderen zoals op de print.
- De printkast van v1.0 past niet.

Extra onderdelen ten opzichte van v1.0: U1 (74AHCT125) met voet, C3 (100 nF), R8 R9 R16 R17 (10k), R11 R12 R13 (100), R14 R15 (1k), en C1 van 10 mm dik. Zie de [bestellijst van Lichtkrant Groot](https://github.com/paulvanderheijden90/ESP32-C3-MQTT-Lichtkrant-Groot/blob/main/print/BESTELLIJST.md).

## Aansluiten

- Eilanden `+5V` en `GND`: voeding van de print, draad van 0,75 mm² of dikker. Er zit geen beveiliging tegen omdraaien op.
- Elke MAX-module krijgt een eigen paar draden naar de verdeelklemmen bij de voeding: 1 klem voor +5V, 1 voor GND.
- Zet een zekering van 2 A in de rode draad naar de print, vlak bij de verdeelklem. Neem samen maximaal 1 A uit de 5V-pinnen.
- Sluit GND op `MAX7219` altijd aan, maar de dikke GND-draad van de voeding eerst. Anders loopt de stroom van de leds door de dunne draad.
- Gebruik één voeding voor alles, zodat print en leds tegelijk aan en uit gaan.
- `IN/UIT`, `SCHERM`, leds en LDR werken hetzelfde als bij [Lichtkrant Groot](https://github.com/paulvanderheijden90/ESP32-C3-MQTT-Lichtkrant-Groot/blob/main/print/README.md#aansluiten).

## Bestellen

Upload `P2000ESP-print-v1.1-gerber.zip`: 2 lagen, 100 × 60 mm, 1,6 mm dik, 1 oz koper, HASL loodvrij. Bij Aisler kan ook het `.kicad_pcb`-bestand.

## Solderen

De plaatjes in het soldeerplan van v1.0 kloppen niet meer: ga uit van de opdruk op deze print. Werk van laag naar hoog:

1. Weerstanden: R1 R2 = 220, R4 = 4k7, R6 R14 R15 = 1k, R11 R12 R13 = 100, R3 R5 R7 R8 R9 R16 R17 = 10k.
2. D1 (1N5819) en D2 (1N4007): streep aan de kant van de `K`.
3. IC-voet U1: **inkeping naar boven**, naar de USB-kant. De chip pas als laatste erin.
4. C2 en C3 (100 nF): maakt niet uit hoe om.
5. Q1 (BC557) en Q2 (SS8050): platte kant zoals getekend, hoogstens 8 mm hoog.
6. Pinnen, voetjes voor 1 ESP, relais K1 en schroefklem J4 (openingen naar de rand).
7. C1 (1000 µF): lange poot bij de `+`.
8. Meet tussen `+5V` en `GND`: geen blijvende piep. ESP en U1 zijn er dan nog uit.
