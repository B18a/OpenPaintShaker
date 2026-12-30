// Copyright 2026 B18a
// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Control logic and menu without hardware access.
// Ablauf und Menü ohne Hardwarezugriff, damit sie sich am PC testen lassen.
#pragma once
#include <stdint.h>
#include <stdio.h>

// ---------- Feste Grenzen ----------
namespace cfg {
constexpr int U_MIN = 60;                // langsamste Drehzahl [U/min]
constexpr int U_GRENZE = 600;            // ab etwa 500 muss das Gerät festgespannt sein
constexpr int U_STUFE = 10;              // Änderung je Raste [U/min]
constexpr float BREMSEN = 300;           // Abbremsen [U/min pro Sekunde]
constexpr uint32_t ENTPRELLEN_MS = 30;
constexpr uint32_t LANG_MS = 800;        // so lange drücken öffnet und schließt das Menü
constexpr uint32_t MENUE_ENDE_MS = 60000;  // ohne Bedienung schließt sich das Menü
}

inline int begrenzt(int x, int unten, int oben) { return x < unten ? unten : x > oben ? oben : x; }

// ---------- Alles, was im Menü steht ----------
struct Einstellungen {
  int16_t drehzahl = 350;     // U/min
  int16_t laufzeit = 120;     // s
  int16_t intervall = 1;      // 0 = gleichmäßig, 1 = Intervall
  int16_t schnell = 10;       // s mit voller Drehzahl
  int16_t langsam = 2;        // s mit U_MIN dazwischen
  int16_t anlauf = 1;         // 0 sanft, 1 normal, 2 schnell
  int16_t obergrenze = 400;   // U/min

  void pruefen() {
    obergrenze = begrenzt(obergrenze, 300, cfg::U_GRENZE);
    drehzahl = begrenzt(drehzahl, cfg::U_MIN, obergrenze);
    laufzeit = begrenzt(laufzeit, 30, 600);
    intervall = begrenzt(intervall, 0, 1);
    schnell = begrenzt(schnell, 5, 60);
    langsam = begrenzt(langsam, 1, 10);
    anlauf = begrenzt(anlauf, 0, 2);
  }
  bool operator==(const Einstellungen &e) const {
    return drehzahl == e.drehzahl && laufzeit == e.laufzeit && intervall == e.intervall &&
           schnell == e.schnell && langsam == e.langsam && anlauf == e.anlauf &&
           obergrenze == e.obergrenze;
  }
};

// Fertige Programme, die Werte kannst du hier anpassen
struct Programm { const char *name; int16_t drehzahl, laufzeit, intervall, schnell, langsam; };
constexpr Programm PROGRAMME[] = {
    {"Thin", 300, 90, 1, 10, 2},
    {"Normal", 350, 120, 1, 10, 2},
    {"Thick", 440, 300, 1, 20, 2},
};
constexpr int PROGRAMM_ZAHL = 3;

enum class Zustand { STOPP, LAEUFT, FERTIG, MENUE };
enum Punkt { PROGRAMM, DREHZAHL, LAUFZEIT, INTERVALL, SCHNELL, LANGSAM, ANLAUF, OBERGRENZE, WERKSWERTE, ZURUECK, PUNKTE };

class Steuerung {
 public:
  Einstellungen e;
  Zustand zustand = Zustand::STOPP;  // nach jedem Einschalten aus
  int soll = 0;                      // eingestellte Drehzahl
  float ist = 0;                     // aktuelle Drehzahl nach der Rampe
  int punkt = 0;                     // gewählter Menüpunkt
  bool aendern = false;              // Wert des Menüpunkts wird gerade verstellt
  bool speichern = false;            // die Hardware soll e sichern

  void laden(const Einstellungen &gespeichert) {
    e = gespeichert;
    e.pruefen();
    soll = e.drehzahl;
  }

  // rasten: gedrehte Rasten seit dem letzten Aufruf, taste: true = gedrückt
  float schritt(int rasten, bool taste, uint32_t jetzt) {
    float dt = erster_ ? 0 : (jetzt - zuletzt_) / 1000.0f;
    if (dt > 0.05f) dt = 0.05f;  // nach einer Pause nicht springen
    zuletzt_ = jetzt;
    erster_ = false;

    Ereignis ereignis = tasteLesen(taste, jetzt);
    if (zustand == Zustand::MENUE) menue(rasten, ereignis, jetzt);
    else betrieb(rasten, ereignis, jetzt);

    float ziel = zustand == Zustand::LAEUFT ? zielImIntervall(jetzt) : 0;
    float auf = (e.anlauf == 0 ? 80 : e.anlauf == 1 ? 150 : 250) * dt, ab = cfg::BREMSEN * dt;
    if (ist < ziel) ist = ist + auf > ziel ? ziel : ist + auf;
    else if (ist > ziel) ist = ist - ab < ziel ? ziel : ist - ab;
    return ist;
  }

  int restSekunden(uint32_t jetzt) const {
    if (zustand != Zustand::LAEUFT) return 0;
    uint32_t um = jetzt - start_, ganz = e.laufzeit * 1000UL;
    return um >= ganz ? 0 : (ganz - um + 999) / 1000;
  }

  const char *programmName() const {
    for (auto &p : PROGRAMME)
      if (e.drehzahl == p.drehzahl && e.laufzeit == p.laufzeit && e.intervall == p.intervall &&
          e.schnell == p.schnell && e.langsam == p.langsam)
        return p.name;
    return "Custom";
  }

  static const char *punktName(int p) {
    static const char *namen[] = {"Program", "Speed", "Runtime", "Interval", "Fast",
                                  "Slow", "Ramp", "Max speed", "Reset", "Exit"};
    return namen[p];
  }

  void punktWert(int p, char *text, size_t groesse) const {
    static const char *anlauf[] = {"soft", "normal", "fast"};
    switch (p) {
      case PROGRAMM: snprintf(text, groesse, "%s", programmName()); break;
      case DREHZAHL: snprintf(text, groesse, "%d rpm", e.drehzahl); break;
      case LAUFZEIT: snprintf(text, groesse, "%d:%02d", e.laufzeit / 60, e.laufzeit % 60); break;
      case INTERVALL: snprintf(text, groesse, "%s", e.intervall ? "on" : "off"); break;
      case SCHNELL: snprintf(text, groesse, "%d s", e.schnell); break;
      case LANGSAM: snprintf(text, groesse, "%d s", e.langsam); break;
      case ANLAUF: snprintf(text, groesse, "%s", anlauf[e.anlauf]); break;
      case OBERGRENZE: snprintf(text, groesse, "%d rpm", e.obergrenze); break;
      case WERKSWERTE: snprintf(text, groesse, "%s", geladen_ ? "done" : "load"); break;
      default: snprintf(text, groesse, "%s", "");
    }
  }

 private:
  enum class Ereignis { NICHTS, UNTEN, KURZ, LANG };

  void betrieb(int rasten, Ereignis ereignis, uint32_t jetzt) {
    if (rasten) {
      for (int r = rasten; r > 0; r--) soll = soll == 0 ? cfg::U_MIN : soll + cfg::U_STUFE;
      for (int r = rasten; r < 0; r++) soll = soll <= cfg::U_MIN ? 0 : soll - cfg::U_STUFE;
      if (soll > e.obergrenze) soll = e.obergrenze;
      if (zustand == Zustand::FERTIG) zustand = Zustand::STOPP;
    }
    if (zustand == Zustand::LAEUFT) {
      // Stopp wirkt sofort beim Drücken, nicht erst beim Loslassen
      if (ereignis == Ereignis::UNTEN) {
        zustand = Zustand::STOPP;
        verbraucht_ = true;
      } else if (soll == 0) {
        zustand = Zustand::STOPP;
      } else if (jetzt - start_ >= e.laufzeit * 1000UL) {
        zustand = Zustand::FERTIG;
      }
    } else if (ereignis == Ereignis::KURZ && soll > 0) {
      zustand = Zustand::LAEUFT;
      start_ = jetzt;
      langsam_ = phaseLaeuft_ = false;
      if (e.drehzahl != soll) {
        e.drehzahl = soll;
        speichern = true;
      }
    } else if (ereignis == Ereignis::LANG) {
      zustand = Zustand::MENUE;
      vorher_ = e;
      punkt = 0;
      aendern = geladen_ = false;
      bedient_ = jetzt;
    }
  }

  void menue(int rasten, Ereignis ereignis, uint32_t jetzt) {
    if (rasten || ereignis != Ereignis::NICHTS) bedient_ = jetzt;
    if (rasten && aendern) wertAendern(rasten);
    else if (rasten) {
      punkt = begrenzt(punkt + rasten, 0, PUNKTE - 1);  // Anfang und Ende sind fest
      geladen_ = false;
    }
    bool zu = ereignis == Ereignis::LANG || jetzt - bedient_ >= cfg::MENUE_ENDE_MS;
    if (ereignis == Ereignis::KURZ) {
      if (punkt == ZURUECK) zu = true;
      else if (punkt == WERKSWERTE) {
        e = Einstellungen();
        geladen_ = true;
      } else aendern = !aendern;
    }
    if (zu) {
      zustand = Zustand::STOPP;
      soll = e.drehzahl;
      if (!(e == vorher_)) speichern = true;
    }
  }

  void wertAendern(int r) {
    switch (punkt) {
      case PROGRAMM: {
        int nr = -1;
        for (int i = 0; i < PROGRAMM_ZAHL; i++)
          if (PROGRAMME[i].name == programmName()) nr = i;
        nr = nr < 0 ? (r > 0 ? 0 : PROGRAMM_ZAHL - 1) : begrenzt(nr + r, 0, PROGRAMM_ZAHL - 1);
        const Programm &p = PROGRAMME[nr];
        e.drehzahl = p.drehzahl;
        e.laufzeit = p.laufzeit;
        e.intervall = p.intervall;
        e.schnell = p.schnell;
        e.langsam = p.langsam;
        if (e.obergrenze < p.drehzahl) e.obergrenze = p.drehzahl;
        break;
      }
      case DREHZAHL: e.drehzahl += r * cfg::U_STUFE; break;
      case LAUFZEIT: e.laufzeit += r * 30; break;
      case INTERVALL: e.intervall = r > 0; break;
      case SCHNELL: e.schnell += r * 5; break;
      case LANGSAM: e.langsam += r; break;
      case ANLAUF: e.anlauf += r; break;
      case OBERGRENZE: e.obergrenze += r * 20; break;
    }
    e.pruefen();
  }

  // Die Zeit einer Phase zählt erst, wenn ihre Drehzahl erreicht ist. Dazwischen
  // dreht er langsam weiter, damit niemand in ein scheinbar ruhendes Gerät greift.
  float zielImIntervall(uint32_t jetzt) {
    if (!e.intervall) return soll;
    float ziel = langsam_ ? cfg::U_MIN : soll;
    if (!phaseLaeuft_) {
      if (ist != ziel) return ziel;
      phaseLaeuft_ = true;
      phase_ = jetzt;
    }
    if (jetzt - phase_ >= (langsam_ ? e.langsam : e.schnell) * 1000UL) {
      langsam_ = !langsam_;
      phaseLaeuft_ = false;
    }
    return langsam_ ? cfg::U_MIN : soll;
  }

  // Eine beim Einschalten schon gedrückte oder klemmende Taste zählt nicht,
  // sie muss erst losgelassen werden.
  Ereignis tasteLesen(bool taste, uint32_t jetzt) {
    if (taste != roh_) {
      roh_ = taste;
      wechsel_ = jetzt;
    }
    if (roh_ != stabil_ && jetzt - wechsel_ >= cfg::ENTPRELLEN_MS) {
      stabil_ = roh_;
      if (stabil_) {
        unten_ = jetzt;
        verbraucht_ = false;
        return Ereignis::UNTEN;
      }
      if (!verbraucht_) return Ereignis::KURZ;
    }
    if (stabil_ && !verbraucht_ && jetzt - unten_ >= cfg::LANG_MS) {
      verbraucht_ = true;
      return Ereignis::LANG;
    }
    return Ereignis::NICHTS;
  }

  Einstellungen vorher_;
  uint32_t zuletzt_ = 0, start_ = 0, wechsel_ = 0, unten_ = 0, phase_ = 0, bedient_ = 0;
  bool erster_ = true, roh_ = true, stabil_ = true, verbraucht_ = true;
  bool langsam_ = false, phaseLaeuft_ = false, geladen_ = false;
};

// Wertet die beiden Encoderspuren aus. Prellen hebt sich dabei von selbst auf.
class Drehgeber {
 public:
  void flanke(bool a, bool b) {
    static const int8_t tabelle[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
    alt_ = ((alt_ << 2) | (a << 1) | b) & 15;
    zaehler = zaehler + tabelle[alt_];
  }
  volatile int32_t zaehler = 0;

 private:
  uint8_t alt_ = 3;
};
