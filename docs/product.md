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

**ESP32-C3 Super Mini**

![Aansluitschema Super Mini](aansluitschema-supermini.png)

**ESP32-C3 met 0,42" OLED**

![Aansluitschema OLED](aansluitschema.png)

| Onderdeel | Pin van de ESP32-C3 | Hoe |
| --- | --- | --- |
| MAX7219 DIN | GPIO 21 (`TX`) | via de 74AHCT125 en 100 Ω |
| MAX7219 CS | GPIO 2 | via de 74AHCT125 en 100 Ω, met 10 kΩ van GPIO 2 naar 3V3 |
| MAX7219 CLK | GPIO 4 | via de 74AHCT125 en 100 Ω, met 10 kΩ van GPIO 4 naar GND |
| MAX7219 VCC / GND | - | elke module direct aan de 5V-voeding |
| Relais | GPIO 10 | laag = aan, via Q1 en Q2 |
| LED 1 (MQTT) | GPIO 1 | via 220 Ω, korte poot aan GND |
| LED 2 (ntfy) | GPIO 20 (`RX`) | via 220 Ω, korte poot aan GND |
| LDR | GPIO 3 | tussen 3V3 en GPIO 3, met 10 kΩ van GPIO 3 naar GND |
| IN/UIT 1 en 2 | GPIO 7 en 0 | via 1 kΩ, met 10 kΩ van de pin naar GND |
| Schermpje van de C3 | GPIO 5 (SDA), 6 (SCL) | zit op het bordje |
| Extern scherm | GPIO 5 (**SCL**), 6 (**SDA**) | gekruist, voeding 3V3 |

- Voeding: 5V, minstens 3 A. Voed de modules en het relais nooit via de ESP. Verbind alle GND's met elkaar.
- Haal de 5V en jumper JP1 los voordat je USB insteekt.
- **Nooit 5V op een pin van de ESP**, ook niet bij IN/UIT. Hij kan maar 3,3V hebben.
- **Geen 230V** op het relais: maximaal 30V en 5 A.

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
| Extern scherm blijft zwart | staat er `GND VCC SCL SDA` op het scherm? Met draden: `SCL` op pin 5, `SDA` op pin 6. Het logboek zegt bij het starten `extern scherm gevonden` |
| Extern scherm: sneeuw of een rare rand | zet `SCHERM_EXTERN` op `2` (0,96 inch) of `3` (1,3 inch) |
| `geen OLED gevonden` | normaal bij een bordje zonder scherm, de rest werkt door |
