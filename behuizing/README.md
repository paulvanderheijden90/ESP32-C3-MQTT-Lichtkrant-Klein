# Behuizing

Twee dingen om te 3D-printen: de [lichtkrant](#lichtkrant) en een [kastje voor de eerdere print](#kastje-voor-de-eerdere-print).

> **Deze versie is nog niet geprint.** De maten zijn alleen in het model gecontroleerd. Print eerst `lichtkrant_part1` en pas een module.

# Lichtkrant

Zwarte lijst voor 3 × MAX7219 4-in-1 (FC-16), om aan de muur te hangen of op een plank te schroeven. Buitenmaat 403,5 × 50,6 × 30 mm. Achter de modules is 13 mm ruimte voor draden.

![Lichtkrant](img/lichtkrant.png)

De modules klikken vast. Rechtsonder zitten 2 ledjes (3 mm), linksonder de LDR.

## Printen

| Bestand | Wat |
| --- | --- |
| `stl/lichtkrant_part1.stl` | rechts, met ledjes |
| `stl/lichtkrant_part2.stl` | midden (2 losse latjes) |
| `stl/lichtkrant_part3.stl` | links, met LDR |
| `stl/lichtkrant_back1.stl`, `back2.stl` | achterplaten (printbed van minstens 210 mm) |

Zwart PETG of PLA, 0,2 mm, 4 wanden, 20 % vulling, zonder support. Leg de voorkant op het bed; de achterplaten met de vlakke kant. Print eerst `part1` en kijk of een module goed klikt.

## In elkaar zetten

![Opbouw](img/opbouw.png)

1. Haal de haakse pinnen van de modules en verbind ze met 5 korte draadjes. Soldeer de draden van de ESP32 direct op de eerste module.
2. Leg de 3 frame-delen met de voorkant naar beneden tegen elkaar, met 2 stukjes filament (3 mm) in elke naad.
3. Druk de modules van achter in het frame tot ze klikken.
4. Steek de ledjes en de LDR van achter in hun gat. Zet de LDR vast met een drupje lijm.
5. Haal de draden door een kabelgat in de achterplaat (40 × 20 mm) of door de opening in de zijkant (18 × 8 mm).
6. Schroef de achterplaten vast met 16 verzonken schroeven van 3 × 12 mm. De kapjes wijzen naar binnen, de brede kant van de sleutelgaten naar beneden (de kant van de ledjes).

## Ophangen

- **Aan de muur:** 2 schroeven van 4 mm, precies 300 mm uit elkaar en waterpas, kop maximaal 8 mm breed en 4 mm hoog. Laat de kop 3 mm uitsteken, hang de lichtkrant erover en laat hem 8 mm zakken.
- **Op een plank:** schroef van achter door de plank en de achterplaat (3 mm schroeven, plankdikte + 12 mm) in plaats van stap 6.

Een module eruit halen: duw de haakjes van achter met een schroevendraaier naar buiten.

## Aanpassen

Open `lichtkrant_frame.scad` in [OpenSCAD](https://openscad.org). Meet vooral de dikte van je modules na (`mod_h`, standaard 12 mm), anders klikken ze niet goed. De ruimte voor draden is `wire_gap`.

# Kastje voor de eerdere print

> **Past niet op de huidige print.** Dit kastje is gemaakt voor een eerdere print van 100 × 72 mm. Print v1.0 is 100 × 60 mm en heeft de schroefgaten op een andere plek.

Voor de eerdere print met ESP32 en relais. De print ligt 5 mm boven de bodem. Buitenmaat 107 × 96 mm, met oren 136 mm breed. Er zijn 2 uitvoeringen:

- **ESP32-C3 met OLED**, direct op de print: 38 mm hoog, met een venster voor het schermpje.
- **SuperMini met antenne op het verloopprintje:** 47 mm hoog, USB hoger en 3,8 mm naar links, en links een gat van 6,5 mm voor een SMA-antennebus.

![Kastje](img/printkast.png)

| Bestand | Wat |
| --- | --- |
| `stl/printkast_bodem.stl`, `printkast_deksel.stl`, `printkast_stopjes.stl` | voor de ESP32-C3 met OLED |
| `stl/printkast_supermini_bodem.stl`, `printkast_supermini_deksel.stl`, `printkast_supermini_stopjes.stl` | voor de SuperMini op het verloopprintje |

Het kastje is stofarm, niet stofdicht of waterdicht: alleen voor binnen, op een droge plek. De stopjes zijn een dopje voor de USB-poort en 2 schuifjes voor de sleuven van de stekkertjes.

Alles ligt al goed op het bed. PETG of PLA, 0,2 mm, 3 wanden, 20 % vulling, zonder support.

![Print in het kastje](img/printkast_open.png)

![Gesloten, met dopje en schuifjes in rood](img/printkast_dicht.png)

![Uitvoering voor het verloopprintje](img/printkast_supermini.png)

1. Schroef het kastje op zijn plek met 4 schroeven van 4 mm door de oren.
2. Steek de draden van de voeding en de 5V van de modules door de lage gaten (links de voeding, daarnaast 3 gaten voor de modules) en soldeer ze op de strips.
3. Schroef de print vast met 4 schroeven van 3 × 8 mm (plaatschroef of schroef voor kunststof).
4. Zet de draden met tie-wraps (tot 4 mm breed) vast op de boogjes in de bodem.
5. De stekkertjes van MAX7219, leds en LDR gaan door de sleuven aan de USB-kant. Leg de draadjes plat naast elkaar en schuif de schuifjes er van boven overheen. De draden van het relais gaan rechts door de 3 gaten recht in de schroefklem.
6. Alleen OLED: lijm een plaatje helder plexiglas van 24 × 19 mm (1 of 2 mm dik) aan de binnenkant in het deksel.
7. Alleen SuperMini: schroef de print vast vóórdat je het verloopprintje erop steekt. Zet de SMA-bus in het gat links en klik het kabeltje op de SuperMini.
8. Haak het deksel aan de USB-kant in en zet het vast met 2 verzonken schroeven van 3 × 12 mm. Druk het dopje in de USB-opening.

Er zijn geen ventilatiegaten. Voel de eerste keer na een uur of het kastje niet heet wordt.

> **Geen 230V**, ook niet in dit kastje.

De hoogtes gaan uit van gewone headers (8,5 mm hoog, 2,5 mm kunststof aan de pinnen). Meet het midden van de USB-poort boven de print: 13,7 mm met OLED, 26,3 mm met verloopprintje. Klopt dat niet, pas dan `usb_z` aan in `printkast.scad`. Kies de uitvoering met `esp`.
