// ============================================================
// lichtkrant.h - alles wat Lichtkrant Klein en Lichtkrant Groot gelijk hebben: meldingen
// verwerken, de wachtrij, de tekst over de lichtkrant, de klok, het OLED, het relais en de
// opdrachten. In beide projecten precies gelijk: pas het niet in 1 project aan.
//
// De Pi bepaalt wat er met een melding gebeurt en stuurt dat mee als een lijstje woorden:
// "doe" op P2000/melding, dezelfde woorden als tag "doe-..." via ntfy:
//   krant          over de lichtkrant
//   oled           op het OLED
//   voorrang       gaat voor andere meldingen
//   relais-15      relais zo veel seconden aan
//   uit1-30        uitgang 1 zo veel seconden aan, ook uit2-30 (alleen Groot)
//   herhaal-3      precies zo vaak voorbij, in plaats van MELDING_HERHALEN en MELDING_MINUTEN
//   helder-10      helderheid 1 tot en met 10, alleen zolang deze melding loopt
//   nacht          lichtkrant, relais en uitgangen werken ook in het donker
//   stil           de leds flitsen niet
//   led-indicatie  alleen de leds, 3 keer traag (testoproep), de rest telt dan niet
//
// De sketch zet eerst KRANT_BLOK (kolommen per blok), KRANT_RIJEN, KRANT_KLOK (blokken voor de
// klok), KRANT_MAX (hoogste aantal kolommen), haalt algemeen.h op, maakt de instellingen
// modules, omgekeerd, klokAan, scrollMs, herhalen, minuten, scherm en naad, en dan dit bestand.
// ============================================================
#pragma once
#include <Wire.h>
#include <U8g2lib.h>

// ---------- Eigen deel: maakt de sketch zelf ----------
int  krantLetter(uint8_t c, uint8_t* kolommen);   // letter zonder lege randen (hoogstens 8), geeft de breedte
void krantUit(const uint8_t* beeld);              // beeld laten zien, 1 byte per kolom, bit 0 = boven
void krantAan(bool aan);                          // elke stap: leds aan of helemaal uit
void krantHelder(int stand);                      // 1 tot en met 10, 0 = gewone helderheid van config.h
bool krantOpdracht(const String& opdracht, const String& rest);   // extra opdrachten, true = bekend
void krantInfo();                                 // extra regel bij "info"

// ---------- Vaste instellingen ----------
const int PIN_RELAIS = 10;                        // actief laag
const uint32_t MATRIX_TEST_MS = 12000;  // opdracht "matrix": 3 s alles aan, 9 s nummers
const uint32_t OLED_MS        = 60000;  // OLED: zo lang een bericht, daarna het verbindingsscherm
const uint32_t OLED_STATUS_MS = 10000;  // OLED: zo lang een statusregel (bijv. wifi verbonden)
const uint32_t DUBBEL_MS      = 300000; // hetzelfde bericht binnen 5 min: al via de andere weg gehad
const uint32_t WACHT_MS       = 600000; // wachtende melding ouder dan 10 min: niet meer tonen
const int      SCHAKEL_MAX    = 600;    // relais en uitgangen: seconden, wat de Pi ook vraagt
const int      HERHAAL_MAX    = 50;
const int      WACHT_MAX      = 20;     // zo veel meldingen kunnen er wachten
const int      GEZIEN_MAX     = 40;     // zo veel berichten onthouden om dubbele te herkennen
const int      KLOK_KOL       = KRANT_KLOK * KRANT_BLOK;

// ---------- Status ----------
int kolommen = 0, breedte = 0;          // echte ledkolommen, en kolommen voor de tekst (met naden)
uint8_t beeld[KRANT_MAX];
uint8_t krantBuf[3000];
int krantLen = 0, krantPos = 0;
int krantRondes = 0;                    // nog te lopen rondes, -1 = blijft rondlopen, 0 = klok
bool krantStatus = false;               // statusregel, die loopt 1 keer voorbij
bool krantGezien = false;               // de melding is vaak genoeg voorbij geweest, een nieuwe mag
struct Melding { String tekst; bool voorrang = false, nacht = false; int herhaal = 0, helder = 0; uint32_t ms = 0; };
Melding nu;                             // de melding die nu loopt
Melding wacht[WACHT_MAX];               // meldingen die wachten op hun beurt, oudste vooraan
int nWacht = 0;
SemaphoreHandle_t krantSlot;            // krantTaak en loop() mogen niet tegelijk aan de tekst zitten
volatile uint32_t matrixTot = 0, meldingTot = 0, voorrangTot = 0;   // tot dan: test, rondlopen, niet verdringen
uint32_t relaisTot = 0;

U8G2* oled = nullptr;                   // nullptr = geen scherm
bool oledGroot = false;                 // 128 x 64 in plaats van 72 x 40
String oledInfo, oledTijd, oledTekst;   // bericht op het OLED: herkomst, tijd en tekst
int oledX = 0, oledTekstBreed = 0;
bool oledVoorrang = false;
uint32_t oledTot = 0;                   // tot dan het bericht, daarna het verbindingsscherm
String oledId;                          // bericht op het OLED, voor "MQTT+ntfy"
char oledBron = 0;                      // 'm', 'n' of 's'
time_t laatstMqtt = 0, laatstNtfy = 0;  // tijd van het laatste bericht per weg
String ontvangerStatus = "online";      // van de Pi, via P2000/status

struct Gezien { String id; uint32_t ms; };
Gezien gezien[GEZIEN_MAX];
int gezienPos = 0;
uint32_t nMeldingen = 0, nTest = 0, nDubbel = 0, nOud = 0, laatsteBerichtMs = 0;
String laatsteBericht = "-";

// ---------- Lichtkrant ----------
// Letters met een accent (UTF-8) omzetten naar gewone letters, de rest wordt een ?.
String zonderAccent(const String& t) {
  static const char van[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYPsaaaaaaaceeeeiiiidnooooo/ouuuuypy";   // U+00C0..U+00FF
  String s;
  s.reserve(t.length());
  for (size_t i = 0; i < t.length(); i++) {
    uint8_t c = t[i];
    if (c < 0x80) s += (char)c;
    else if (c == 0xC3 && i + 1 < t.length()) s += van[(uint8_t)t[++i] & 0x3F];
    else if (c >= 0xC0) {
      while (i + 1 < t.length() && ((uint8_t)t[i + 1] & 0xC0) == 0x80) i++;
      s += '?';
    }
  }
  return s;
}

int tekstMaken(const String& t, uint8_t* doel, int plaats) {   // tekst naar kolommen, geeft de breedte
  uint8_t c[8];
  int len = 0;
  for (size_t n = 0; n < t.length(); n++) {
    int w = krantLetter(t[n], c);
    for (int k = 0; k <= w && len < plaats; k++) doel[len++] = k < w ? c[k] : 0;
  }
  return len;
}

void krantTekst(const String& tekst, int rondes) {
  krantLen = tekstMaken(zonderAccent(tekst), krantBuf, sizeof(krantBuf));
  krantPos = 0;
  krantRondes = rondes;
}

void krantKolom(int x, uint8_t v) {              // geteld vanaf links zoals je ervoor staat
  if (omgekeerd) {                               // links en rechts, en boven en onder wisselen
    uint8_t om = 0;
    for (int b = 0; b < KRANT_RIJEN; b++) if (v & (1 << b)) om |= 1 << (KRANT_RIJEN - 1 - b);
    v = om;
    x = kolommen - 1 - x;
  }
  beeld[x] = v;
}

// Tijdens een update: stilstaande tekst in het midden, zo volledig als er past.
void krantUpdate() {
  static uint8_t k[KRANT_MAX + 8];
  String procent = String(updateProcent) + "%";
  int w = 0;
  for (String t : { String(String("Update ") + updateNieuw + " " + procent), String(String("Update ") + procent), procent }) {
    w = tekstMaken(t, k, sizeof(k)) - 1;
    if (w <= kolommen) break;
  }
  int begin = max(0, (kolommen - w) / 2);
  for (int x = 0; x < kolommen; x++) krantKolom(x, x >= begin && x - begin < w ? k[x - begin] : 0);
  krantUit(beeld);
}

void cijfer(uint8_t* doel, int getal) {          // in het midden van 5 kolommen
  uint8_t c[8] = {0};
  int w = min(krantLetter('0' + getal, c), 5);
  memcpy(doel + (5 - w) / 2, c, w);
}

// Opdracht "matrix": eerst alle leds aan, daarna op elk blok zijn nummer, links = 1
// (10 = 0, 11 = 1). Staat links geen 1, dan klopt MATRIX_MODULES of de volgorde niet.
bool krantTest() {
  static int vorige = 0;
  int fase = !nogBezig(matrixTot) ? 0 : matrixTot - millis() > MATRIX_TEST_MS - 3000 ? 1 : 2;
  if (fase == vorige) return fase > 0;
  vorige = fase;
  for (int m = 0; m < modules; m++) {
    uint8_t c[KRANT_BLOK] = {0};
    if (fase == 1) memset(c, 0xFF >> (8 - KRANT_RIJEN), sizeof(c));
    if (fase == 2) cijfer(c + (KRANT_BLOK - 5) / 2, (m + 1) % 10);
    for (int k = 0; k < KRANT_BLOK; k++) krantKolom(m * KRANT_BLOK + k, c[k]);
  }
  krantUit(beeld);
  krantPos = 0;
  return fase > 0;
}

// Uren en minuten, rechts uitgelijnd. De dubbele punt knippert. Klok nog niet gezet: leeg.
void klokMaken(uint8_t* k) {
  memset(k, 0, KLOK_KOL);
  if (!klokOk()) return;
  time_t t = time(nullptr);
  struct tm tm;
  localtime_r(&t, &tm);
  const int punt = KLOK_KOL - 13;                // kolom van de dubbele punt
  const int los = KRANT_BLOK > 5;                // blokken van 8: cijfers 1 kolom uit elkaar, bij 5 elk op een eigen blok
  cijfer(k + punt - 12, tm.tm_hour / 10);
  cijfer(k + punt - 7 + los, tm.tm_hour % 10);
  cijfer(k + punt + 3 - los, tm.tm_min / 10);
  cijfer(k + punt + 8, tm.tm_min % 10);
  if (millis() % 1000 < 500) k[punt] = los ? 0x24 : 0x14;
}

void krantBegin(const Melding& m) {              // melding op de lichtkrant, vanaf het begin
  nu = m;
  krantGezien = krantStatus = false;
  meldingTot = millis() + max(minuten, 1) * 60000UL;
  voorrangTot = m.voorrang && herhalen && !m.herhaal ? (uint32_t)meldingTot : millis();
  krantTekst(m.tekst, m.herhaal ? m.herhaal : herhalen ? -1 : 1);
}

void wachtWeg(int i) {
  for (nWacht--; i < nWacht; i++) wacht[i] = wacht[i + 1];
  wacht[nWacht].tekst = "";
}

// Achteraan in de wachtrij (of vooraan). Vol: de oudste gewone melding vervalt.
void wachtErbij(const Melding& m, bool vooraan) {
  if (nWacht == WACHT_MAX) {
    int weg = 0;
    while (weg < nWacht - 1 && wacht[weg].voorrang) weg++;
    wachtWeg(weg);
  }
  int plek = vooraan ? 0 : nWacht;
  for (int i = nWacht; i > plek; i--) wacht[i] = wacht[i - 1];
  wacht[plek] = m;
  nWacht++;
}

bool krantMag(const Melding& m) { return licht || m.nacht; }        // mag nu te zien zijn
bool krantVast() { return krantMag(nu) && nu.voorrang && nogBezig(voorrangTot); }   // gewone meldingen moeten wachten

// Volgende uit de wachtrij, voorrang eerst en dan de oudste. In het donker alleen meldingen met
// "nacht". false = niets of nog niet.
bool krantVolgende() {
  for (int i = nWacht - 1; i >= 0; i--) if (millis() - wacht[i].ms > WACHT_MS) wachtWeg(i);
  int k = -1;
  for (int i = 0; i < nWacht; i++)
    if (krantMag(wacht[i]) && (k < 0 || (wacht[i].voorrang && !wacht[k].voorrang))) k = i;
  if (k < 0 || (!wacht[k].voorrang && krantVast())) return false;
  Melding m = wacht[k];
  wachtWeg(k);
  if (krantRondes != 0 && !krantGezien && !krantStatus) wachtErbij(nu, true);   // stond stil in het donker
  krantBegin(m);
  return true;
}

void krantStap() {                               // 1 kolom opschuiven
  if (updateProcent >= 0) {                      // update: met het beeld uit schrijven, tenzij dat geen kwaad kan
    bool toon = licht && (!UPDATE_PAUZE_MS || updatePauze);
    krantAan(toon);
    static int vorig = -1;
    static bool stond = false;
    if (toon && (vorig != updateProcent || !stond)) krantUpdate();
    vorig = updateProcent;
    stond = toon;
    return;
  }
  if (nWacht && !krantStatus && (krantRondes == 0 || !krantMag(nu))) krantVolgende();
  bool melding = krantRondes != 0 && !krantStatus;
  bool aan = licht || (melding && nu.nacht);
  static int stand = 0;
  int wil = melding ? nu.helder : 0;
  if (wil != stand) krantHelder(stand = wil);
  krantAan(aan);
  if (krantTest() || !aan) return;

  // Loopt er geen tekst, dan staat rechts de klok (elke halve seconde bijgewerkt).
  static uint32_t vorigHalf = 0;
  bool klokBeurt = klokAan && krantRondes == 0 && millis() / 500 != vorigHalf;
  if (krantRondes == 0 && !klokBeurt) return;
  if (krantRondes != 0 && ++krantPos > breedte + krantLen) {   // ronde klaar
    krantPos = 0;
    if (krantRondes > 1) krantRondes--;          // herhaal-3: eerst alle rondes
    else {
      krantGezien = true;
      bool blijft = krantRondes < 0 && (nogBezig(meldingTot) || (licht && (!klokAan || minuten == 0)));
      krantStatus = false;
      if (!krantVolgende() && !blijft) krantRondes = 0;        // niets meer te tonen: klok
    }
  }
  uint8_t k[KLOK_KOL];
  if (klokBeurt) {
    vorigHalf = millis() / 500;
    klokMaken(k);
  }
  for (int x = 0; x < kolommen; x++) {           // tekst komt rechts binnen
    int i = (naad ? x + x / KRANT_BLOK : x) - (breedte - krantPos);
    uint8_t v = i >= 0 && i < krantLen && !klokBeurt ? krantBuf[i] : 0;
    if (klokBeurt && x >= kolommen - KLOK_KOL) v = k[x - (kolommen - KLOK_KOL)];
    krantKolom(x, v);
  }
  krantUit(beeld);
}

// Eigen taak met voorrang en een vaste maat. In loop() zou de tekst haperen door OLED en netwerk.
void krantTaak(void*) {
  TickType_t maat = xTaskGetTickCount();
  for (;;) {
    vTaskDelayUntil(&maat, pdMS_TO_TICKS(scrollMs));
    xSemaphoreTake(krantSlot, portMAX_DELAY);
    krantStap();
    xSemaphoreGive(krantSlot);
  }
}

// Nieuwe melding vanuit loop(). Elke melding loopt minstens 1 keer helemaal voorbij, een nieuwe
// wacht zo lang. Voorrang gaat meteen en blijft een tijdje staan. true = meteen te zien.
bool krantNieuw(const Melding& m) {
  bool meteen = true;
  xSemaphoreTake(krantSlot, portMAX_DELAY);
  if (krantRondes == 0 || krantStatus) krantBegin(m);
  else if (m.tekst == nu.tekst && m.voorrang == nu.voorrang && m.nacht == nu.nacht) {   // zelfde alarm nog eens: langer laten staan
    nu.ms = m.ms;
    meldingTot = millis() + max(minuten, 1) * 60000UL;
    if (krantRondes > 0) krantRondes = max(krantRondes, m.herhaal);
    else if (m.voorrang) voorrangTot = meldingTot;
  } else if (!krantMag(m) && !krantMag(nu)) {    // donker: de nieuwste bewaren, maar verse voorrang laten staan
    meteen = m.voorrang || !nu.voorrang || millis() - nu.ms > WACHT_MS;
    if (meteen) krantBegin(m);
  } else if (krantMag(m) && (!krantMag(nu) || (m.voorrang && !nu.voorrang))) {   // meteen, de andere komt daarna alsnog
    if (!krantGezien) wachtErbij(nu, true);
    krantBegin(m);
  } else if (krantMag(m) && krantGezien && nWacht == 0 && (m.voorrang || !krantVast())) krantBegin(m);
  else {
    meteen = false;
    bool staatEr = false;
    for (int i = 0; i < nWacht; i++) staatEr |= wacht[i].tekst == m.tekst;
    if (!staatEr) wachtErbij(m, false);
  }
  xSemaphoreGive(krantSlot);
  return meteen;
}

// ---------- OLED: verbindingsscherm of bericht ----------
// Tekst wit op zwart, of (vol) zwart op een wit vlak.
void oledTekstVlak(int x, int y, int b, int h, const char* t, bool vol, int dx, int dy) {
  if (vol) oled->drawBox(x, y, b, h);
  oled->setDrawColor(vol ? 0 : 1);
  oled->drawStr(x + dx, y + dy, t);
  oled->setDrawColor(1);
}

// Regel: naam, OK / WEG / UIT en de tijd van het laatste bericht. WEG knippert.
void oledRegel(int y, const char* naam, bool aan, bool ok, time_t laatst) {
  bool g = oledGroot;
  oled->setFont(g ? u8g2_font_helvB12_tr : u8g2_font_6x10_tr);
  oled->drawStr(0, y, naam);
  oled->setFont(g ? u8g2_font_6x13_tr : u8g2_font_5x7_tr);
  if (!aan) oled->drawStr(g ? 54 : 28, y - 1, "UIT");
  else if (ok) oledTekstVlak(g ? 50 : 26, g ? y - 13 : y - 9, g ? 28 : 18, g ? 16 : 11, "OK", true, g ? 8 : 4, g ? 12 : 8);
  else if (millis() % 1000 < 600) {
    oled->drawFrame(g ? 50 : 26, g ? y - 13 : y - 9, g ? 28 : 18, g ? 16 : 11);
    oled->drawStr(g ? 55 : 28, y - 1, "WEG");
  }
  oled->drawStr(g ? 98 : 47, y - 1, laatst ? klok(laatst).c_str() : "--:--");
}

void oledTeken() {
  if (!oled) return;
  bool g = oledGroot, bericht = nogBezig(oledTot);
  int rechts = g ? 98 : 47, basis = g ? 10 : 7;
  const uint8_t* klein = g ? u8g2_font_6x13_tr : u8g2_font_5x7_tr;
  const uint8_t* mini = g ? u8g2_font_6x13_tr : u8g2_font_4x6_tr;
  int b = g ? 128 : 72;
  oled->clearBuffer();
  oled->setDrawColor(1);

  // balk: links de verbinding, rechts de versie (in het donker om de 2 s "nacht")
  oled->setFont(mini);
  if (WiFi.status() != WL_CONNECTED) oled->drawStr(0, basis, "wifi weg");
  else if (bericht) oled->drawStr(0, basis, (String(mqttOk ? "MQTT " : "- ") + (ntfyOk ? "ntfy" : "-")).c_str());
  else if (ontvangerStatus != "online") oled->drawStr(0, basis, ("Pi " + ontvangerStatus).c_str());
  else {
    oled->drawStr(0, basis, updateBezig && updateProcent < 0 ? "update?" : "wifi ok");
    if (lichtsensor) oledTekstVlak(g ? 53 : 31, 0, g ? 22 : 14, g ? 12 : 9, "LDR", !licht, 2, basis);
  }
  const char* hoek = !licht && millis() % 4000 < 2000 ? "nacht" : VERSIE;
  oled->drawStr(b - oled->getStrWidth(hoek), basis, hoek);
  oled->setFont(klein);
  oled->drawHLine(0, g ? 13 : 10, b);

  if (updateProcent >= 0) {
    String procent = String(updateProcent) + "%";
    oled->drawStr(0, g ? 28 : 19, ("update " + String(updateNieuw)).c_str());
    oled->drawFrame(0, g ? 33 : 22, b, g ? 12 : 8);
    oled->drawBox(0, g ? 33 : 22, b * updateProcent / 100, g ? 12 : 8);
    oled->drawStr((b - oled->getStrWidth(procent.c_str())) / 2, g ? 60 : 39, procent.c_str());
  } else if (bericht) {
    oled->drawStr(0, g ? 27 : 19, oledInfo.c_str());           // herkomst, bijv. "MQTT+ntfy"
    oled->drawStr(rechts, g ? 27 : 19, oledTijd.c_str());
    oled->setFont(g ? u8g2_font_helvB18_tr : u8g2_font_helvB14_tr);
    oled->drawStr(oledX, g ? 55 : 37, oledTekst.c_str());
  } else {
    oledRegel(g ? 36 : 23, "MQTT", mqttAan, mqttOk, laatstMqtt);
    oledRegel(g ? 60 : 37, "ntfy", ntfyAan, ntfyOk, laatstNtfy);
  }
  oled->sendBuffer();
}

// Een bericht met voorrang blijft staan: andere teksten komen er dan niet overheen (false).
bool oledToon(const char* info, const String& tijd, const String& tekst, uint32_t ms, bool voorrang) {
  if (!voorrang && oledVoorrang && nogBezig(oledTot)) return false;
  oledVoorrang = voorrang;
  oledInfo = info;
  oledTijd = tijd;
  oledTekst = zonderAccent(tekst);
  oledId = "";
  oledX = 0;
  oledTot = millis() + ms;
  if (!oled) return true;
  oled->setFont(oledGroot ? u8g2_font_helvB18_tr : u8g2_font_helvB14_tr);
  oledTekstBreed = oled->getStrWidth(oledTekst.c_str());
  oledTeken();
  return true;
}

void oledStap() {
  static uint32_t vorige = 0;
  if (millis() - vorige < 50) return;
  vorige = millis();
  int b = oledGroot ? 128 : 72;
  if (oledTekstBreed > b) {                      // past niet: rondlopen
    oledX -= oledGroot ? 3 : 2;
    if (oledX < -oledTekstBreed) oledX = b;
  }
  oledTeken();
}

void oledBegin() {                               // 0 = geen, 1 = intern 0,42", 2 = extern 0,96", 3 = extern 1,3"
  Wire.begin(PIN_SDA, PIN_SCL);
  if (scherm) for (int adres : { 0x3C, 0x3D }) { // sommige externe schermen staan op 0x3D
    Wire.beginTransmission(adres);
    if (Wire.endTransmission() != 0) continue;
    oledGroot = scherm > 1;
    if (scherm == 1) oled = new U8G2_SSD1306_72X40_ER_F_HW_I2C(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
    else if (scherm == 2) oled = new U8G2_SSD1306_128X64_NONAME_F_HW_I2C(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
    else oled = new U8G2_SH1106_128X64_NONAME_F_HW_I2C(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
    oled->setI2CAddress(adres << 1);
    oled->begin();
    oled->setContrast(255);
    break;
  }
  logf("START", oled ? "OLED gevonden" : scherm ? "geen OLED gevonden" : "zonder OLED");
}

// ---------- Berichten ----------
const char* wegNaam(char bron) { return bron == 'm' ? "MQTT" : bron == 'n' ? "ntfy" : "opdracht"; }

// Elk bericht komt normaal 2 keer: via MQTT en via ntfy. De eerste telt.
bool alGezien(const String& id) {
  for (Gezien& g : gezien) if (g.id == id && millis() - g.ms < DUBBEL_MS) return true;
  gezien[gezienPos] = { id, millis() };
  gezienPos = (gezienPos + 1) % GEZIEN_MAX;
  return false;
}

struct Bericht {
  String id, titel, tekst;
  long tijd = 0;                                 // toen verstuurde de Pi het, seconden sinds 1970
  bool krant = false, oled = false, voorrang = false, nacht = false, stil = false, ledIndicatie = false;
  int relais = 0, uit[2] = {0, 0}, herhaal = 0, helder = 0;

  // "relais-15" -> 15. Een woord zonder getal telt niet.
  static void getal(const String& w, const char* begin, int hoog, int& doel) {
    if (w.startsWith(begin) && isDigit(w[strlen(begin)])) doel = constrain((int)w.substring(strlen(begin)).toInt(), 0, hoog);
  }
  void doe(const String& w) {                    // 1 woord van de Pi, onbekende woorden tellen niet
    if (w == "krant") krant = true;
    else if (w == "oled") oled = true;
    else if (w == "voorrang") voorrang = true;
    else if (w == "nacht") nacht = true;
    else if (w == "stil") stil = true;
    else if (w == "led-indicatie") ledIndicatie = true;
    getal(w, "relais-", SCHAKEL_MAX, relais);
    getal(w, "uit1-", SCHAKEL_MAX, uit[0]);
    getal(w, "uit2-", SCHAKEL_MAX, uit[1]);
    getal(w, "herhaal-", HERHAAL_MAX, herhaal);
    getal(w, "helder-", 10, helder);
  }
};

void verwerk(Bericht& b, char bron) {            // bron: 'm' = MQTT, 'n' = ntfy, 's' = opdracht
  if (b.tekst.isEmpty()) b.tekst = b.titel;
  if (b.tekst.isEmpty()) return;
  if (b.id.isEmpty()) b.id = b.tekst;            // debug heeft geen id
  if (bron != 's') {
    klokUitBericht(b.tijd);
    (bron == 'm' ? laatstMqtt : laatstNtfy) = time(nullptr);
    if (alGezien(b.id)) {
      nDubbel++;
      if (oledId == b.id && oledBron != bron) oledInfo = oledBron == 'm' ? "MQTT+ntfy" : "ntfy+MQTT";
      logf("BERICHT", "ook via %s binnen", wegNaam(bron));
      return;
    }
  }
  long laat = klokOk() && b.tijd > 0 ? (long)time(nullptr) - b.tijd : 0;
  laatsteBericht = b.titel + ": " + b.tekst;
  laatsteBerichtMs = millis();
  logf("BERICHT", "via %s, %ld s onderweg: %s", wegNaam(bron), laat, laatsteBericht.c_str());
  if (b.ledIndicatie) {                          // testoproep: alleen de leds
    nTest++;
    testTot = millis() + TEST_MS;
    return;
  }
  if (bron != 's' && laat > maxOudSec) {         // geen relais meer voor een oud alarm
    nOud++;
    logf("ACTIE", "te oud, overgeslagen");
    return;
  }

  if (!b.stil) knipperTot = millis() + KNIPPER_MS;
  if (b.oled && oledToon((String(bron == 's' ? "" : "via ") + wegNaam(bron)).c_str(),
                         klokOk() ? klok(b.tijd > 0 ? b.tijd : time(nullptr)) : String(), laatsteBericht, OLED_MS, b.voorrang)) {
    oledId = b.id;
    oledBron = bron;
  }
  bool meteen = false, mag = licht || b.nacht;
  if (b.krant) {
    Melding m;
    m.tekst = b.tekst;
    m.voorrang = b.voorrang;
    m.nacht = b.nacht;
    m.herhaal = b.herhaal;
    m.helder = b.helder;
    m.ms = millis();
    meteen = krantNieuw(m);
    nMeldingen++;
  }
  if (mag) {
    nachtActief = b.nacht;                       // gaat het licht uit, dan blijft dit aan
    if (b.relais) relaisTot = millis() + b.relais * 1000UL;
    for (int i = 0; i < 2; i++) {                // een getal van de Pi gaat voor INUIT_1 en INUIT_2
      bool vanzelf = b.relais && (uitBij[i] == 1 || (uitBij[i] == 2 && b.voorrang));
      if (b.uit[i] || vanzelf) uitTot[i] = millis() + (b.uit[i] ? b.uit[i] : uitgangSec) * 1000UL;
    }
  }
  logf("ACTIE", "lichtkrant %s%s%s, relais %d s%s", !b.krant ? "niet" : !mag ? "bewaard" : meteen ? "meteen" : "wacht op zijn beurt",
       b.voorrang ? ", voorrang" : "", b.nacht ? ", ook in het donker" : "", mag ? b.relais : 0, mag ? "" : " (donker: alles uit)");
}

void eigenMqtt(const String& topic, const String& inhoud, bool) {
  Bericht b;
  if (topic == "P2000/status") {                 // online / gestopt / offline
    if (inhoud != ontvangerStatus) oledToon("Pi", "", "Ontvanger " + inhoud, OLED_STATUS_MS, false);
    ontvangerStatus = inhoud;
    logf("MQTT", "ontvanger op de Pi: %s", inhoud.c_str());
  } else if (topic == "P2000/debug") {           // gewone tekst
    b.titel = "P2000 debug";
    b.tekst = inhoud;
    b.oled = true;
    verwerk(b, 'm');
  } else if (topic == "P2000/melding") {
    JsonDocument p;
    DeserializationError fout = deserializeJson(p, inhoud);
    if (fout) {
      nJsonFout++;
      logf("MQTT", "onleesbaar bericht (%s): %.200s", fout.c_str(), inhoud.c_str());
      return;
    }
    b.id = p["id"] | "";
    b.titel = p["titel"] | "";
    b.tekst = p["tekst"] | "";
    b.tijd = p["unix"] | 0L;
    if (!p["doe"].is<JsonArray>()) logf("MQTT", "bericht zonder \"doe\": werk p2000_ontvanger.py op de Pi bij");
    for (JsonVariant w : p["doe"].as<JsonArray>()) b.doe(w | "");
    verwerk(b, 'm');
  }
}

void eigenNtfy(JsonDocument& m) {
  Bericht b;
  b.titel = m["title"] | "";
  b.tekst = m["message"] | "";
  b.tijd = m["time"] | 0L;
  for (JsonVariant v : m["tags"].as<JsonArray>()) {
    String tag = v | "";
    if (tag.startsWith("doe-")) b.doe(tag.substring(4));
    else if (tag.startsWith("id-")) b.id = tag.substring(3);
  }
  verwerk(b, 'n');
}

// ---------- Eigen deel voor algemeen.h ----------
bool eigenAbonneren() { return mqtt.subscribe("P2000/#", 1); }
bool eigenMqttDirect(const char*, const uint8_t*, size_t) { return false; }   // alles gaat via loop()
void eigenNtfyStap() {}
void eigenLicht() { if (!licht && !nachtActief) relaisTot = millis(); }
bool eigenBezig() { return krantRondes != 0 && !krantStatus && krantMag(nu) && (krantRondes > 0 || nogBezig(meldingTot)); }

void eigenStatus() {
  logf("MONITOR", "berichten: %lu meldingen, %lu test, %lu dubbel, %lu te oud, %lu onleesbaar", (unsigned long)nMeldingen,
       (unsigned long)nTest, (unsigned long)nDubbel, (unsigned long)nOud, (unsigned long)nJsonFout);
  logf("MONITOR", "laatste bericht %s: %s",
       laatsteBerichtMs ? (duur(millis() - laatsteBerichtMs) + " geleden").c_str() : "nog geen", laatsteBericht.c_str());
  logf("MONITOR", "OLED %s, relais %s", oled ? "ok" : "geen", nogBezig(relaisTot) ? "aan" : "uit");
}

void eigenInfo() {
  logf("INFO", "lichtkrant %d blokken, %d ms per kolom, scherm %d", modules, scrollMs, scherm);
  krantInfo();
}

bool eigenOpdracht(const String& opdracht, const String& rest) {
  Bericht b;                                     // bericht nadoen, zonder de Pi
  b.titel = "Opdracht";
  b.tekst = rest.length() ? rest : "Proef " + opdracht;
  b.tijd = time(nullptr);
  b.krant = b.oled = true;
  if (opdracht == "test") b.ledIndicatie = true;
  else if (opdracht == "debug") b.krant = false;
  else if (opdracht == "melding") b.relais = 15;
  else if (opdracht == "uitruk") { b.relais = 15; b.voorrang = true; }
  else if (opdracht == "doe") {                  // doe krant,helder-10,herhaal-3 Dit is de tekst
    int spatie = rest.indexOf(' ');
    String woorden = (spatie < 0 ? rest : rest.substring(0, spatie)) + ",";
    b.tekst = spatie < 0 ? String("Proef") : rest.substring(spatie + 1);
    b.krant = b.oled = false;
    for (int van = 0, tot; (tot = woorden.indexOf(',', van)) >= 0; van = tot + 1) b.doe(woorden.substring(van, tot));
  } else if (opdracht == "matrix") {
    logf("OPDRACHT", "3 s alle leds aan, dan de nummers van %d blokken, links = 1%s", modules, licht ? "" : " (donker: lichtkrant is uit)");
    matrixTot = millis() + MATRIX_TEST_MS;
    return true;
  } else if (opdracht == "help") {
    logf("OPDRACHT", "  test            testoproep nadoen (alleen leds)");
    logf("OPDRACHT", "  debug <tekst>   alleen OLED en leds");
    logf("OPDRACHT", "  proef <tekst>   regionaal proefalarm nadoen (zonder relais)");
    logf("OPDRACHT", "  melding <tekst> melding nadoen, met relais");
    logf("OPDRACHT", "  uitruk <tekst>  zelfde, maar met voorrang");
    logf("OPDRACHT", "  doe <woorden> <tekst>  zelf kiezen, bijvoorbeeld: doe krant,helder-10,herhaal-3 Proef");
    logf("OPDRACHT", "  matrix          lichtkrant testen: alles aan, dan de bloknummers");
    krantOpdracht("help", "");
    return true;
  } else if (opdracht != "proef") return krantOpdracht(opdracht, rest);
  verwerk(b, 's');
  return true;
}

// ---------- Start en loop ----------
void lichtkrantPinnen() {                        // helemaal vooraan in setup(): na een reset mag er niets blijven branden
  digitalWrite(PIN_RELAIS, HIGH);                // eerst uit, dan pas uitgang: relais klikt niet
  pinMode(PIN_RELAIS, OUTPUT);
  algemeenPinnen();                              // haalt ook de instellingen op
  kolommen = modules * KRANT_BLOK;
  breedte = naad ? modules * (KRANT_BLOK + 1) - 1 : kolommen;
}

void lichtkrantStart() {                         // na algemeenMonitor()
  krantSlot = xSemaphoreCreateMutex();
  if (!krantSlot || xTaskCreate(krantTaak, "krant", 4096, nullptr, 3, nullptr) != pdPASS) {
    logf("START", "FOUT: te weinig geheugen voor de lichtkrant, opnieuw over 10 s");
    delay(10000);
    ESP.restart();
  }
  oledBegin();
  oledToon("V" VERSIE, "", "Wifi verbinden...", OLED_STATUS_MS, false);
  algemeenVerbinden();
}

void lichtkrantLoop() {
  static bool wifiGemeld = false, relaisVorig = false;
  if (!wifiGemeld && WiFi.status() == WL_CONNECTED) {
    wifiGemeld = true;
    String t = "Versie " VERSIE ", wifi " + WiFi.SSID() + " " + WiFi.localIP().toString();
    oledToon("status", "", t, OLED_STATUS_MS, false);
    xSemaphoreTake(krantSlot, portMAX_DELAY);
    if (krantRondes == 0) { krantStatus = true; krantTekst(t, 1); }   // 1 keer over de lichtkrant
    xSemaphoreGive(krantSlot);
  }
  algemeenStap();                                // berichten, update, licht, monitor, leds en IN/UIT
  oledStap();

  // verlopen tijden meeschuiven: anders lijken ze na 25 dagen aanstaan opnieuw bezig (relais!)
  for (uint32_t* t : { &relaisTot, &oledTot }) if (!nogBezig(*t)) *t = millis();
  for (volatile uint32_t* t : { &matrixTot, &meldingTot, &voorrangTot }) if (!nogBezig(*t)) *t = millis();

  bool relais = nogBezig(relaisTot);
  digitalWrite(PIN_RELAIS, relais ? LOW : HIGH);
  if (relais != relaisVorig) logf("RELAIS", "%s", relais ? "aan" : "uit");
  relaisVorig = relais;
}
