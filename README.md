# ESP32-C3 MQTT Lichtkrant Klein

Kleine P2000-lichtkrant met MAX7219-modules op een ESP32-C3 met 0,42"-OLED of een ESP32-C3 Super Mini. Krijgt de meldingen van [Rpi-P2000-home](https://github.com/paulvanderheijden90/Rpi-P2000-home) (privé).

**Versie 1.0.2** · verbindingscode 1.0.1

![Lichtkrant](behuizing/img/lichtkrant.png)

> **Stand van zaken:** versie 1.0.0 compileert en is in een emulator getest, maar draaide nog niet op een bordje. De behuizing is nog niet geprint.

## Print v1.1

![Voor- en achterkant van print v1.1](print-v1.1/P2000ESP-print-v1.1.png)

Er past **één** ESP op, met de USB naar de rand:

| Plek | Bordje | Voetjes |
| --- | --- | --- |
| A | ESP32-C3 met 0,42" OLED | J1 en J2 |
| B | ESP32-C3 Super Mini | J12 en J13 |

Zet `PRINT_VERSIE` op `11` in `config.h` en upload 1 keer via USB. Op de oude print v1.0 past de Super Mini alleen met een [verloopprintje](print/README.md#verloopprintje-voor-een-supermini-met-antenne).

## Documentatie

| Wat | Waar |
| --- | --- |
| Verbinding: wifi, MQTT, ntfy, leds en storingen | [docs/verbinding.md](docs/verbinding.md) |
| Berichten: voorbeelden van alles wat je kunt sturen | [docs/berichten.md](docs/berichten.md) |
| Product: aansluiten, instellen en opdrachten | [docs/product.md](docs/product.md) |
| Print v1.1: solderen en bestellen | [print-v1.1/](print-v1.1/README.md), oude print: [print/](print/README.md) |
| 3D-geprinte lijst en kastje | [behuizing/](behuizing/README.md) |
| Uitleg op 1 A4, om op te hangen | [handleiding-kazerne.pdf](docs/handleiding-kazerne.pdf) |
| Wijzigingen | [CHANGELOG.md](CHANGELOG.md) |

## Installeren

1. Installeer in de Arduino IDE **esp32** van Espressif, versie 3.3 of hoger. Kies het bord *ESP32C3 Dev Module*.
2. Zet **USB CDC On Boot** op *Enabled*. Zet **Partition Scheme** op *Huge APP (3MB No OTA/1MB SPIFFS)*, anders krijg je de fout `Sketch too big`. Updates via wifi blijven werken: de map heeft een eigen indeling (`partitions.csv`).
3. Installeer de bibliotheken **MD_MAX72XX**, **WebSockets** (Markus Sattler), **ArduinoJson** (7), **U8g2** en **PubSubClient** (Nick O'Leary).
4. Kopieer `lichtkrant_klein/geheim.example.h` naar `lichtkrant_klein/geheim.h` en vul de regels met `<<<` in: wifi, logins, ntfy-kanaal en een eigen naam bij `APPARAAT`. Kijk daarna of `config.h` klopt voor dit bordje. Heb je print v1.1, zet dan `PRINT_VERSIE` op `11`.
5. Haal eerst jumper JP1 van de print, of zonder print de voeding los. Steek dan pas de USB-kabel in.
6. Klik op *Verify* en daarna op *Upload*. Lukt dat niet: houd **BOOT** vast, druk op **RESET**, laat **BOOT** los en probeer opnieuw.
7. Haal USB los, zet JP1 terug en zet de voeding aan. LED 1 en LED 2 horen allebei te branden.

**Bijwerken** gaat vanzelf: bij elke start en als de wifi terugkomt haalt het bordje een nieuwe versie van GitHub. Zie [verbinding.md](docs/verbinding.md#bijwerken). Alleen de eerste keer moet via USB.

## Nieuwe versie uitbrengen

1. Verander de code en probeer hem via USB op één bordje.
2. Maak `VERSIE` in `lichtkrant_klein/lichtkrant_klein.ino` hoger, bijvoorbeeld van `1.0.0` naar `1.0.1`. Zet het in `CHANGELOG.md`.
3. Zet het op `main`. GitHub bouwt hem in een paar minuten (tabblad *Actions*).
4. Herstart de bordjes, of stuur de opdracht `update`.

> Een extra naast de pieper, geen vervanging. Zonder stroom of internet komt er niets binnen.
