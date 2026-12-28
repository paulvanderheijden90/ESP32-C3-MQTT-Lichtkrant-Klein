# Print v1.0.1

Print waar de ESP32-C3, het relais en alle aansluitingen op zitten. 100 × 72 mm, 2 lagen. De pinnen zijn gelijk aan die in de software.

![Aansluitschema](P2000ESP-print-v1.0-aansluitschema.png)

> **Geen 230V aansluiten.** Het relais op deze print is voor maximaal 30V en 5A.

> **Nieuw en nog niet gemaakt:** de aansluiting `SCHERM`. De print is met de computer gecontroleerd (geen open verbindingen of kortsluitingen). Er zijn ook oudere printen, zonder `SCHERM`.

## Bestanden

Op v1.0.1 staat meer uitleg dan op v1.0: bij de aansluitingen, en op de achterkant wat de leds betekenen. Alleen de opdruk is anders. Sporen, gaten en onderdelen zijn gelijk, dus de bestanden met v1.0 in de naam gelden ook voor v1.0.1.

| Bestand | Waarvoor |
| --- | --- |
| `P2000ESP-print-v1.0.1.kicad_pcb` | ontwerp (KiCad), met artikelnummers. Ook om te bestellen bij Aisler |
| `P2000ESP-print-v1.0.1-gerber.zip` | bestellen bij bijvoorbeeld JLCPCB |
| `P2000ESP-print-v1.0-soldeerplan.pdf` | **soldeerplan**, stap voor stap met plaatjes |
| `P2000ESP-print-v1.0-onderdelen.csv` | onderdelenlijst voor 1 print |
| `P2000ESP-print-v1.0-aansluitschema.pdf` | aansluitschema om te printen (A4) |
| `P2000ESP-print-v1.0.1.png` | voor- en achterkant |
| `P2000ESP-verloopprintje-supermini.png` | verloopprintje voor een SuperMini met antenne |

Bestellen: 2 lagen, 1,6 mm dik, 1 oz koper.

De print is gemaakt voor het ESP32-C3-bordje met 0,42" OLED: rijen 17,78 mm uit elkaar. Met de USB naar boven zit linksboven `5V` en rechtsboven `10`.

## Aansluiten

| Plek op de print | Wat |
| --- | --- |
| Strip `IN` | 5V-voeding, minstens 3 A. Let op plus en min: er zit geen beveiliging op |
| Strip `MAX` (3×) | 5V en GND van de MAX-modules |
| `MAX7219` | GND, DIN, CS en CLK naar de DIN-kant van module 1 |
| `LED 1`, `LED 2` | `LED 1` = MQTT, `LED 2` = ntfy. Leds, zonder extra weerstand. Lange poot aan de + |
| `LDR` | lichtsensor, maakt niet uit hoe om |
| `COM` en `NO` | lamp of zoemer die aangaat bij een melding |
| `SCHERM` | extern scherm, zie [Extern scherm](#extern-scherm) |
| `EXTRA PINNEN` | vrije ESP-pinnen (TX/21, 2, 5, 6, 8, 9), elk met 3,3V en GND. Nooit 5V op de IO-rij |
| `VOEDING` | extra 5V, 3,3V en GND |

**Jumper JP1** geeft de ESP 5V van de voeding. Haal hem eraf als de USB-kabel erin zit.

Pin 5 en 6 zijn ook van het scherm (I²C), pin 8 is de blauwe led en pin 9 de BOOT-knop.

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

## Solderen

Volg het [soldeerplan](P2000ESP-print-v1.0-soldeerplan.pdf). Het belangrijkste:

- Diodes D1 en D2: streep aan de kant van de `K`.
- Elco C1: lange poot bij de `+`.
- Q1 is een BC557, Q2 een BC337: platte kant zoals getekend.
- **SS8050 in plaats van BC337 op Q2:** soldeer hem omgedraaid, dus met de platte kant andersom dan getekend.
- Meet vóór het aanzetten of er geen kortsluiting is tussen de 5V- en GND-strip, met de ESP er nog uit.

## Verloopprintje voor een SuperMini met antenne

Voor meer wifi-bereik kan er een ESP32-C3 SuperMini met externe antenne op de print. Die past er niet direct in: de pinrijen zitten 15,24 mm uit elkaar in plaats van 17,78 mm en de volgorde is anders. Dit verloopprintje lost dat op. De code en `config.h` blijven gelijk; zonder OLED meldt de seriële monitor `geen OLED gevonden`.

> **Nog niet gebouwd of getest.** De pinvolgorde is de gebruikelijke van een SuperMini. Controleer de opdruk op je bordje en volg altijd de naam.

![Verbindingen op het verloopprintje](P2000ESP-verloopprintje-supermini.png)

Gaatjes geteld van boven, met de USB naar boven:

| SuperMini | Print v1.0 | Voor |
| --- | --- | --- |
| 5V (links 1) | 5V (links 1) | voeding |
| GND (links 2) | GND (links 2) | voeding |
| 3V3 (links 3) | 3V3 (links 3) | LDR en relaissturing |
| 0 (links 8) | 0 (links 8) | MAX7219 DIN |
| 4 (links 4) | 4 (rechts 7) | MAX7219 CLK |
| 7 (rechts 3) | 7 (rechts 4) | MAX7219 CS |
| 10 (rechts 6) | 10 (rechts 1) | relais |
| 1 (links 7) | 1 (links 7) | LED 1 |
| 20 (rechts 7) | RX (links 4) | LED 2 |
| 3 (links 5) | 3 (rechts 8) | LDR, alleen als je die gebruikt |

Nodig: dubbelzijdige gaatjesprint met doorgemetalliseerde gaatjes (minstens 9 × 8), 2 male en 2 female headers van 1×8, geïsoleerd draad.

1. Soldeer de male headers aan de onderkant (vierkantjes). Steek ze daarbij in print v1.0, zodat ze recht staan.
2. Leg de brugjes 5V, GND, 3V3, 1 en 0, en daarna de geïsoleerde draadjes 4, 3, 7, 10 en 20 → RX.
3. Soldeer de female headers op de bovenkant (rondjes), met de SuperMini erin om ze uit te lijnen.
4. Meet zonder spanning alle verbindingen door. 5V, 3V3 en GND mogen geen contact met elkaar maken.

Pin 2, 5, 6, 8, 9 en TX bij `EXTRA PINNEN` en de aansluiting `SCHERM` werken met dit printje niet, tenzij je die ook doorverbindt.
