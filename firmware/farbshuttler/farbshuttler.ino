// OpenPaintShaker firmware: ESP32-C3 Super Mini + A4988 + rotary encoder + TFT
// Copyright 2026 B18a
// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
//
// Arduino IDE: board package "esp32" 3.0 or newer, board "ESP32C3 Dev Module",
//              "USB CDC On Boot: Enabled"
// Library:     "GFX Library for Arduino" (Moon On Our Nation)
//
// Controls:    turn = speed, short press = start/stop, hold = menu
//
// Never connect USB and the 5 V from the LM2596 at the same time.
//
// Settings you may need to change (code comments below are in German):
//   DISPLAY_RUND          0 = 2.25" ST7789 76x284, 1 = round 1.28" GC9A01
//   DISPLAY_INVERS        1 if the colours look like a negative
//   DISPLAY_DREHUNG       bar display: 1 or 3, round display: 0 to 3
//   FLANKEN_JE_RASTE      2 if only every second detent counts
//   DREHRICHTUNG_TAUSCHEN true if the knob works the wrong way round
// Presets (Thin, Normal, Thick) are in PROGRAMME in logik.h.

#include <Arduino_GFX_Library.h>
#include <Preferences.h>
#include "logik.h"

// Die Anzeige ist auf Englisch, Texte stehen hier und in logik.h.

// ---------- Hier anpassen ----------
#define DISPLAY_RUND 0             // 0 = 2,25" ST7789 76x284, 1 = 1,28" GC9A01 rund
#define DISPLAY_INVERS 0           // auf 1, wenn die Farben wie ein Negativ aussehen
#define DISPLAY_DREHUNG 1          // Balken: 1 oder 3, rund: 0 bis 3
constexpr int SCHRITTE_PRO_U = 200 * 8;  // 1,8-Grad-Motor, MS1+MS2 an 3V3, MS3 an GND = 1/8
constexpr int FLANKEN_JE_RASTE = 4;       // 2, wenn erst jede zweite Raste zählt
constexpr bool DREHRICHTUNG_TAUSCHEN = false;

// ---------- Anschlüsse ----------
constexpr int PIN_ENC_A = 3, PIN_ENC_B = 5, PIN_TASTE = 20;  // CLK, DT, SW
constexpr int PIN_STEP = 4, PIN_EN = 6;                      // DIR fest an GND
constexpr int PIN_MOSI = 7, PIN_SCK = 10, PIN_CS = 0, PIN_DC = 1, PIN_RST = 21;

constexpr uint16_t SCHWARZ = 0x0000, WEISS = 0xFFFF, ORANGE = 0xFC00, GRUEN = 0x07E0;
constexpr uint8_t PWM_BITS = 10;
constexpr uint32_t START_HZ = 200;       // langsamster Schritttakt

Arduino_DataBus *bus = new Arduino_ESP32SPI(PIN_DC, PIN_CS, PIN_SCK, PIN_MOSI);
#if DISPLAY_RUND
Arduino_GFX *gfx = new Arduino_GC9A01(bus, PIN_RST, DISPLAY_DREHUNG, !DISPLAY_INVERS);
#else
Arduino_GFX *gfx = new Arduino_ST7789(bus, PIN_RST, DISPLAY_DREHUNG, DISPLAY_INVERS,
                                      76, 284, 82, 18, 82, 18);
#endif

Steuerung steuerung;
Preferences speicher;

// ---------- Motor ----------
void motorSetzen(float upm) {
  static uint32_t taktHz = 0;
  static uint32_t steht = 0;
  uint32_t hz = upm <= 0 ? 0 : (uint32_t)(upm / 60.0f * SCHRITTE_PRO_U);
  if (hz && hz < START_HZ) hz = START_HZ;
  if (hz == taktHz) {
    // Nach einer halben Sekunde Stillstand stromlos, damit der Motor kühl bleibt
    if (!hz && millis() - steht > 500) digitalWrite(PIN_EN, HIGH);
    return;
  }
  if (hz) {
    digitalWrite(PIN_EN, LOW);
    ledcChangeFrequency(PIN_STEP, hz, PWM_BITS);
    if (!taktHz) ledcWrite(PIN_STEP, 1 << (PWM_BITS - 1));
  } else {
    ledcWrite(PIN_STEP, 0);
    steht = millis();
  }
  taktHz = hz;
}

// ---------- Drehgeber ----------
Drehgeber geber;

void IRAM_ATTR geberFlanke() {
  geber.flanke(digitalRead(PIN_ENC_A), digitalRead(PIN_ENC_B));
}

int rastenHolen() {
  static int32_t verbraucht = 0;
  int32_t neu = (geber.zaehler - verbraucht) / FLANKEN_JE_RASTE;
  verbraucht += neu * FLANKEN_JE_RASTE;
  return DREHRICHTUNG_TAUSCHEN ? -neu : neu;
}

// ---------- Anzeige ----------
constexpr int ZEILEN = 4;
String zeilenText[ZEILEN];
uint16_t zeilenFarbe[ZEILEN];

// balken: Schwarz auf farbigem Grund, für den gewählten Menüpunkt
void zeile(int nr, const String &text, int groesse, int y, uint16_t farbe, bool balken = false) {
  uint16_t merker = balken ? farbe ^ 1 : farbe;
  if (zeilenText[nr] == text && zeilenFarbe[nr] == merker) return;
  zeilenText[nr] = text;
  zeilenFarbe[nr] = merker;
  gfx->fillRect(0, y - balken, gfx->width(), 8 * groesse + 1, balken ? farbe : SCHWARZ);
  gfx->setTextSize(groesse);
  gfx->setTextColor(balken ? SCHWARZ : farbe);
  gfx->setCursor((gfx->width() - 6 * groesse * (int)text.length()) / 2, y);
  gfx->print(text);
}

// Betrieb und Menü teilen die Zeilen anders auf, beim Wechsel wird alles gelöscht
void seite(bool menue) {
  static bool alt = false;
  if (alt == menue) return;
  alt = menue;
  gfx->fillScreen(SCHWARZ);
  for (auto &t : zeilenText) t = "";
}

void anzeigen(const String &gross, const String &a, const String &b, uint16_t farbe) {
  seite(false);
#if DISPLAY_RUND
  zeile(0, gross, 4, 80, farbe);
  zeile(1, a, 2, 130, WEISS);
  zeile(2, b, 2, 155, WEISS);
#else
  zeile(0, gross, 4, 10, farbe);
  zeile(1, b.length() ? a + " " + b : a, 2, 52, WEISS);
#endif
}

// Liste mit vier Punkten, der gewählte ist farbig hinterlegt: grün = wählen,
// orange mit < > = Wert ändern
void menueAnzeigen() {
#if DISPLAY_RUND
  constexpr int SPALTEN = 18, OBEN = 80, ABSTAND = 21;
#else
  constexpr int SPALTEN = 23, OBEN = 2, ABSTAND = 19;
#endif
  static int erster = 0;
  seite(true);
  if (steuerung.punkt < erster) erster = steuerung.punkt;
  if (steuerung.punkt >= erster + ZEILEN) erster = steuerung.punkt - ZEILEN + 1;

  for (int i = 0; i < ZEILEN; i++) {
    int p = erster + i;
    bool gewaehlt = p == steuerung.punkt, aendern = gewaehlt && steuerung.aendern;
    char wert[24], rechts[28], text[64];
    steuerung.punktWert(p, wert, sizeof wert);
    snprintf(rechts, sizeof rechts, aendern ? "<%s>" : "%s", wert);
    snprintf(text, sizeof text, "%-9s%*s", Steuerung::punktName(p), SPALTEN - 9, rechts);
    zeile(i, text, 2, OBEN + i * ABSTAND, aendern ? ORANGE : gewaehlt ? GRUEN : WEISS, gewaehlt);
  }
}

void anzeigeAktualisieren() {
  switch (steuerung.zustand) {
    case Zustand::MENUE:
      menueAnzeigen();
      break;
    case Zustand::STOPP:
      if (steuerung.soll == 0) anzeigen("STOP", "Set speed", "", ORANGE);
      else anzeigen(String(steuerung.soll) + " rpm", "Press=Start", "Hold=Menu", GRUEN);
      break;
    case Zustand::LAEUFT: {
      int upm = (int)(steuerung.ist / 10 + 0.5f) * 10;
      char rest[32];
      int s = steuerung.restSekunden(millis());
      snprintf(rest, sizeof rest, "%d:%02d left", s / 60, s % 60);
      anzeigen(String(upm) + " rpm", rest, steuerung.e.intervall ? "Interval" : "", WEISS);
      break;
    }
    case Zustand::FERTIG:
      anzeigen("Done", "Press=Start", "Hold=Menu", GRUEN);
      break;
  }
}

// ---------- Werte behalten ----------
constexpr uint32_t KENNUNG = 1;  // erhöhen, wenn sich Einstellungen ändert

void einstellungenLaden() {
  Einstellungen e;
  speicher.begin("shuttler", false);
  if (speicher.getUInt("kennung", 0) == KENNUNG && speicher.getBytesLength("werte") == sizeof e)
    speicher.getBytes("werte", &e, sizeof e);
  steuerung.laden(e);
}

void einstellungenSichern() {
  steuerung.speichern = false;
  speicher.putBytes("werte", &steuerung.e, sizeof steuerung.e);
  speicher.putUInt("kennung", KENNUNG);
}

void setup() {
  digitalWrite(PIN_EN, HIGH);  // Treiber aus, bis der Motor wirklich laufen soll
  pinMode(PIN_EN, OUTPUT);
  digitalWrite(PIN_EN, HIGH);
  ledcAttach(PIN_STEP, START_HZ, PWM_BITS);
  ledcWrite(PIN_STEP, 0);

  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_TASTE, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), geberFlanke, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_B), geberFlanke, CHANGE);

  Serial.begin(115200);
  einstellungenLaden();
  delay(300);  // Versorgung und Display nach dem Einschalten erst stabil werden lassen
  // 20 MHz statt Standardtakt, weil das Displaykabel etwas länger sein kann
  if (!gfx->begin(20000000)) Serial.println("Display not responding");
  gfx->setTextWrap(false);
  gfx->fillScreen(SCHWARZ);
}

void loop() {
  static uint32_t naechsterTakt = 0, naechsteAnzeige = 0;
  uint32_t jetzt = millis();
  if ((int32_t)(jetzt - naechsterTakt) >= 0) {
    naechsterTakt = jetzt + 10;
    motorSetzen(steuerung.schritt(rastenHolen(), digitalRead(PIN_TASTE) == LOW, jetzt));
    if (steuerung.speichern) einstellungenSichern();
  }
  if ((int32_t)(jetzt - naechsteAnzeige) >= 0) {
    naechsteAnzeige = jetzt + 200;
    anzeigeAktualisieren();
  }
}
