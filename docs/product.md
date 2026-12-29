# Lichtkrant Klein 1.0.3

Alles wat alleen bij dit product hoort. Wifi, MQTT, ntfy en leds staan in [verbinding.md](verbinding.md), voorbeelden van alle berichten in [berichten.md](berichten.md).

## Wat doet hij

| Bericht | Lichtkrant | OLED | Leds | Relais |
| --- | --- | --- | --- | --- |
| melding | tekst loopt rond | tekst, 1 minuut | 10 s flitsen | aan |
| regionaal proefalarm | tekst loopt rond | tekst, 1 minuut | 10 s flitsen | **uit** |
| debug van de Pi | niets | tekst, 1 minuut | 10 s flitsen | uit |
| landelijke testoproep | niets | alleen de tijd | 3 trage flitsen | uit |

- Elke melding loopt minstens 1 keer helemaal voorbij, nieuwe wachten op hun beurt (hoogstens 20, en niet langer dan 10 minuten).
- Een uitruk van Steenbergen (`brwstb` of `homealarm`) gaat voor en blijft minstens een minuut staan.
- In het donker blijft alleen de laatste melding bewaard, of een uitruk van de laatste 10 minuten.
- Zonder melding staat rechts de klok, op de laatste 4 blokjes.
- **Donker** (30 seconden): lichtkrant en relais blijven uit, **ook bij een uitruk**, tenzij de Pi `nacht` meestuurt. OLED en leds werken door.

**OLED in rust:** achter MQTT en ntfy staat `OK`, `WEG` of `UIT`, met de tijd van het laatste bericht. Bovenaan staat `Pi gestopt` of `Pi offline` als de ontvanger thuis niet werkt, en `LDR` in een gevuld vakje als het donker is. Rechtsboven staat de versie. Kijkt hij naar een update, dan staat er even `update?`. Bij een bericht zie je of het via MQTT, ntfy of allebei kwam.

![OLED-schermen](oled_schermen.png)

De Pi bepaalt dit per soort melding, met het lijstje `DOEN` in `config.py` op de Pi:

| Woord | Wat de lichtkrant doet |
| --- | --- |
| `krant` | tekst over de lichtkrant |
| `oled` | tekst op het schermpje |
| `voorrang` | gaat voor andere meldingen en blijft langer staan |
| `relais-15` | relais 15 seconden aan, 1 tot en met 600 |
| `uit1-30`, `uit2-30` | uitgang 1 of 2 zo lang aan, wat er ook bij `INUIT` staat (Lichtkrant Groot en Klein) |
| `herhaal-3` | tekst precies 3 keer voorbij, 1 tot en met 50. Alleen `voorrang` komt ertussen, daarna begint hij opnieuw |
| `helder-10` | helderheid 1 tot en met 10, alleen voor deze melding. Feller = meer stroom |
| `nacht` | lichtkrant, relais en uitgangen werken ook in het donker |
| `stil` | de leds flitsen niet |
| `led-indicatie` | alleen de leds, 3 keer traag. De andere woorden tellen dan niet |

## Aansluiten

**ESP32-C3 met 0,42" OLED**

![Aansluitschema](aansluitschema.png)

**ESP32-C3 Super Mini**

![Aansluitschema Super Mini](aansluitschema-supermini.png)

Deze schema's zijn voor zelf bedraden. De pinnen zijn bij beide bordjes en op de print gelijk. Voor print v1.0: zie het [schema van de print](../print/README.md).

| Van | Naar | Pin van de ESP32-C3 |
| --- | --- | --- |
| MAX7219 CLK | ESP | GPIO 4 |
| MAX7219 DIN | ESP | GPIO 21 (`TX`) |
| MAX7219 CS | ESP | GPIO 2, met 10 kΩ van GPIO 2 naar 3V3 |
| IN/UIT 1 en 2, naar keuze | ESP, 3,3V | GPIO 7 en 0 |
| MAX7219 VCC / GND | 5V-voeding | - |
| Relaismodule IN (laag = aan) | ESP | GPIO 10 |
| Relaismodule VCC / GND | 5V-voeding | - |
| LED 1, via 220 Ω | ESP, korte poot aan GND | GPIO 1 |
| LED 2, via 220 Ω | ESP, korte poot aan GND | GPIO 20 (`RX`) |
| LDR | tussen 3V3 en GPIO 3, met 10 kΩ van GPIO 3 naar GND | GPIO 3 |
| Schermpje van de C3 | zit op het bordje | GPIO 5 (SDA), 6 (SCL) |
| Extern scherm, naar keuze | ESP, gekruist | GPIO 5 (**SCL**), 6 (**SDA**) |

- Voeding: 5V, minstens 3 A. Voed de MAX en het relais nooit via de ESP. Verbind alle GND's met elkaar.
- De 10 kΩ op GPIO 2 laat de ESP goed opstarten. Op de print zit hij er al op (R8).
- Haal de 5V los, of met de print jumper JP1, voordat je USB insteekt.
- **Geen 230V** op het relais van de print: maximaal 30V en 5 A.

- **Nooit 5V op de pin van IN/UIT.** De ESP kan maar 3,3V hebben.

### Op een breadboard

Bouw de lichtkrant op zoals op de print, dan test je ook echt de print. Zet dus de 74AHCT125 (U1) ertussen:

| Van de ESP | In op U1 | Uit op U1, via 100 Ω | Naar module 1 |
| --- | --- | --- | --- |
| GPIO 21 (`TX`) | pin 2 | pin 3 | DIN |
| GPIO 2 | pin 5 | pin 6 | CS |
| GPIO 4 | pin 9 | pin 8 | CLK |

- U1 pin 13 en 14 aan 5V. Pin 1, 4, 7, 10 en 12 aan GND. Pin 11 blijft vrij.
- 100 nF tussen pin 14 en pin 7, vlak bij U1.
- 10 kΩ van GPIO 2 naar 3V3 en 10 kΩ van GPIO 4 naar GND.

Met de print: zie [print v1.0](../print/README.md).

## Instellingen

Deel PRODUCT in `config.h`:

| Instelling | Standaard | Wat |
| --- | --- | --- |
| `MATRIX_MODULES` | `12` | aantal blokjes van 8x8, een strip van 4-in-1 = 4 |
| `MATRIX_OMGEKEERD` | `0` | `1` = beeld 180° draaien |
| `MATRIX_HELDER` | `2` | helderheid 0 tot en met 15, feller = meer stroom |
| `MATRIX_KLOK` | `1` | klok aan of uit |
| `MATRIX_SCROLL_MS` | `40` | snelheid, lager is sneller |
| `MELDING_HERHALEN` | `1` | `0` = 1 keer voorbij |
| `MELDING_MINUTEN` | `1` | zo lang loopt een melding rond, `0` = blijven lopen |
| `INUIT_1`, `INUIT_2` | `1`, `2` | pin 7 en 0. Uitgang: `0` alleen met opdracht, `1` elke melding, `2` alleen met voorrang. `3` = ingang |
| `UITGANG_SECONDEN` | `15` | zo lang gaan de uitgangen aan |

## Opdrachten

Naast die voor [alle bordjes](berichten.md#alle-bordjes):

| Opdracht | Wat |
| --- | --- |
| `test` | testoproep nadoen |
| `debug <tekst>` | debugbericht nadoen |
| `melding <tekst>` | melding nadoen, met relais |
| `uitruk <tekst>` | uitruk Steenbergen nadoen, gaat voor |
| `proef <tekst>` | regionaal proefalarm nadoen, zonder relais |
| `doe krant,helder-10,herhaal-3 Proef` | zelf woorden kiezen en proberen |
| `matrix` | 3 seconden alles aan, dan op elk blokje zijn nummer |

## Problemen

| Wat je ziet | Wat je doet |
| --- | --- |
| Lichtkrant donker | zit DIN op pin 21 en CS op pin 2? Is het licht genoeg? Kijk met `ldr` en `status` |
| `matrix`: links staat geen 1 | `MATRIX_MODULES` klopt niet |
| Tekst op zijn kop | zet `MATRIX_OMGEKEERD` op `1` |
| Blokjes vallen uit of flikkeren | voeding te zwak, of GND niet doorverbonden |
| Extern scherm blijft zwart | staat er `GND VCC SCL SDA` op het scherm? Bij zelf bedraden: `SCL` op pin 5, `SDA` op pin 6. Het logboek zegt bij het starten `extern scherm gevonden` |
| Extern scherm: sneeuw of een rare rand | zet `SCHERM_EXTERN` op `2` (0,96 inch) of `3` (1,3 inch) |
| `geen OLED gevonden` | normaal bij een bordje zonder scherm, de rest werkt door |
