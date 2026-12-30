# OpenPaintShaker Bauanleitung

[English version](BUILD_GUIDE.md)

## Sicherheit zuerst

- Finger, Haare und Kabel von Schwinge und Kurbel fernhalten. Nie ohne Haube laufen lassen.
- Vor jedem Flaschenwechsel ausschalten. Deckel fest zudrehen.
- Nur ein fertiges, geschlossenes Kleinspannungs-Netzteil verwenden. Nie Netzspannung in das Gehäuse legen.
- USB und Netzteil nie gleichzeitig anschließen, sobald der LM2596 eingebaut ist. ESP32 oder PC können sonst Schaden nehmen.
- Das Gerät ist hoch und leicht. Auf eine ebene, rutschfeste Fläche stellen. Über 400 U/min festspannen, nicht mit der Hand halten.
- Im Betrieb dabeibleiben. Buchsen und Schrauben regelmäßig auf Risse und Spiel prüfen.
- Dies ist ein Hobbyprojekt ohne Zertifizierung. Nachbau und Betrieb auf eigene Gefahr.

## Druckteile

![Alle Druckteile](images/printed_parts.png)

PLA geht. Für den Ständer ist PETG besser, weil der Motor warm wird. Die STL-Dateien liegen schon richtig auf dem Bett, also nicht drehen.

| Datei | Anzahl | Wände | Füllung | Filament |
| --- | --- | --- | --- | --- |
| gehaeuse | 1 | 4 | 25 % | 187 g |
| staender | 1 | 4 | 25 % | 133 g |
| bodenplatte | 1 | 4 | 25 % | 48 g |
| schwinge | 1 | 5 | 40 % | 48 g |
| kurbelscheibe | 1 | 5 | 60 % | 30 g |
| haube | 1 | 3 | 25 % | 19 g |
| frontblende\_balken | 1 | 4 | 30 % | 17 g |
| deckelhalter | 1 | 5 | 50 % | 8 g |
| encoderknopf | 1 | 4 | 40 % | 5 g |
| drehknopf | 1 | 5 | 60 % | 3 g |
| lagerbuchse\_gross | 3 | 5 | 100 % | wenig |
| lagerbuchse\_klein | 1 | 5 | 100 % | wenig |
| displayklammer\_balken | 2 | 4 | 100 % | wenig |

- Zuerst Frontblende, eine große Buchse und die Kurbelscheibe drucken. Daran Display, 608-Lager und Motorwelle anprobieren, dann erst die großen Teile starten.
- „Elephant foot compensation“ einschalten. Eine breit gedrückte erste Schicht macht die Passungen zu eng.
- Der Ordner für das runde 1,28-Zoll-Display enthält eine andere Frontblende und andere Klammern. Standard ist das 2,25-Zoll-Balkendisplay.

## Einkaufsliste

### Mechanik

| Teil | Anzahl | Wofür |
| --- | --- | --- |
| M3 × 10 Zylinderkopf (ISO 4762) | 17 | Motor, Blende, Displayklammern, Boden, Haube |
| M3 × 20 Zylinderkopf (ISO 4762) | 6 | Ständer, Kurbelklemmung, Drehknopf |
| M3 × 8 Gewindestift (DIN 913) | 1 | Encoderknopf |
| M3-Stoppmutter (DIN 985) | 5 | Ständer, Haube |
| M3-Mutter | 3 | Kurbelklemmung, Deckelhalter |
| M5 × 35 Sechskant, Vollgewinde (ISO 4017) | 2 | Lagerachsen |
| M5-Stoppmutter (DIN 985) | 2 | Lagerachsen |
| M5-Unterlegscheibe | 2 | Lagerachsen |
| Kugellager 608 (8 × 22 × 7 mm) | 2 | Kurbel und Langloch |
| Gummifuß selbstklebend, 12 × 4 mm | 4 | Boden |
| Klettband | 1 | Hält die Flasche |

### Elektronik

| Teil | Anzahl | Hinweis |
| --- | --- | --- |
| NEMA17-Schrittmotor, 1,8° | 1 | Körper bis 48 mm, Welle 5 mm mit Abflachung, 20 bis 24 mm ab Flansch |
| ESP32-C3 Super Mini | 1 |  |
| A4988-Modul mit Kühlkörper | 1 |  |
| Display 2,25 Zoll ST7789, 76 × 284 Pixel, SPI | 1 | Platine 73,2 × 21,1 mm |
| Drehgeber mit Taster (KY-040) | 1 | Gewinde M7, Achse 6 mm |
| LM2596-Modul, einstellbar | 1 | 43,6 × 21 mm, auf 5,0 V einstellen |
| Wippschalter KCD1 | 1 | Ausschnitt etwa 19 × 13 mm, nur für Kleinspannung |
| DC-Einbaubuchse 5,5 × 2,1 mm | 1 | Lochmaß 11 mm |
| Netzteil 12 bis 24 V DC, ab 2 A | 1 | Plus innen. 24 V gibt mehr Kraft bei hoher Drehzahl |
| Elko 100 µF, 35 V | 1 | Schützt den A4988, nicht weglassen |
| Widerstand 10 kΩ | 1 | Hält den Treiber beim Start aus |
| Schottky-Diode 1N5819 | 1 | 1N4001 geht auch |
| Litze 0,14 mm² und 0,5 mm² | 1 Satz | Signale, dazu Versorgung und Motor |
| Schrumpfschlauch, Kabelbinder, Schaumklebeband 1 mm | 1 Satz |  |
| USB-C-Datenkabel | 1 | Zum Programmieren |

Werkzeug: Inbus 1,5 und 2,5 mm, zwei 8er-Schlüssel, Lötkolben, Multimeter.

## Verdrahtung

[![Schaltbild](../wiring/schaltbild_de.png)](../wiring/schaltbild_de.svg)

Drähte direkt an die Pins der Module löten, je etwa 20 cm. Alle GND-Punkte gehören zusammen.

| Von | Nach |
| --- | --- |
| Display VCC, GND | ESP32 3V3, GND |
| Display SCL, SDA | GPIO10, GPIO7 |
| Display RST, DC, CS | GPIO21, GPIO1, GPIO0 |
| Display BL | GND. Bleibt es dunkel, an 3V3 |
| Drehgeber +, GND | ESP32 3V3 (nicht 5 V), GND |
| Drehgeber CLK, DT, SW | GPIO3, GPIO5, GPIO20 |
| A4988 STEP, ENABLE | GPIO4, GPIO6 |
| Widerstand 10 kΩ | Zwischen ENABLE und 3V3 |
| A4988 VDD, MS1, MS2 | 3V3 |
| A4988 MS3, DIR, beide GND | GND |
| A4988 RESET | SLEEP (beide Pins brücken) |
| Motorspule A, Spule B | 1A und 1B, 2A und 2B |
| Buchse, Mittelstift | Schalter, dann A4988 VMOT und LM2596 IN+ |
| Buchse, Außenkontakt | GND und LM2596 IN− |
| Elko 100 µF | Direkt an VMOT und GND, Minus-Streifen an GND |
| LM2596 OUT+ | Diode, dann ESP32 5V. Der Ring zeigt zum ESP32 |
| LM2596 OUT− | GND |

Die zwei Adern einer Motorspule haben Durchgang zueinander. Die Paare mit dem Multimeter suchen, die Farben sind nicht einheitlich.

## Zusammenbau

![Explosionsansicht](images/exploded_view.png)

### A. Elektronik auf dem Tisch testen

1. Display und Drehgeber an den ESP32 löten. Das Netzteil bleibt ausgesteckt.
2. USB anschließen und das Programm aufspielen (siehe unten). Das Display sollte den Startbildschirm zeigen, der Knopf die Drehzahl ändern.
3. USB abziehen.
4. Nur den LM2596 an das Netzteil anschließen und am Trimmer auf 5,0 V einstellen. Erst danach den ESP32 anschließen, zu viel Spannung zerstört ihn.

### B. Ständer und Motor

1. Vier M3-Stoppmuttern seitlich in die Taschen der Gehäuseflanken schieben.
2. Eine M5-Stoppmutter oben hinten in das tiefe Sechskantfach des Ständers drücken.
3. Motor von hinten mit vier M3 × 10 befestigen. Der Stecker zeigt nach oben.
4. Ständer auf das Gehäuse schieben und mit vier M3 × 20 festschrauben.
5. Motorkabel durch das Loch unter dem Motor ins Gehäuse führen.

### C. Kurbel und Schwinge

![Kurbel, Lager und Schwinge](images/mechanism.png)

1. M3-Mutter in den Schacht der Kurbelscheibe, eine M5 × 35 in ihr Sechskantfach. Die Klemmschraube M3 × 20 ein paar Umdrehungen eindrehen.
2. Scheibe auf die Welle schieben, bis sie vorn etwa 1 mm herausragt. Die Klemmschraube zeigt auf die flache Seite der Welle.
3. Scheibe drehen, bis die Klemmschraube nach links zeigt. Durch das seitliche Loch mit einem geraden 2,5er-Inbus festziehen. Von Hand drehen: nichts darf schleifen.
4. Ein 608-Lager von vorn in die Schwinge drücken, nur auf den Außenring.
5. M3-Mutter und M3 × 20 in den Drehknopf setzen. Die zweite M3-Mutter in die lange Nut der Schwinge legen und den Deckelhalter anschrauben.
6. Auf die andere M5 × 35 eine Scheibe, eine große Buchse und das zweite 608 stecken. Von vorn durch das Langloch schieben, von hinten die zweite große Buchse aufstecken.
7. Die dritte große Buchse auf den Kurbelzapfen, Bund zur Scheibe. Schwinge aufsetzen und die obere Achse in die Mutter im Ständer drehen.
8. Unten die kleine Buchse, Scheibe und M5-Stoppmutter anbringen. Beide Achsen nur handfest anziehen, sie klemmen auf Kunststoff.
9. Kurbel zehn volle Umdrehungen von Hand drehen. Die Schwinge sollte leicht laufen und seitlich etwa 0,5 mm Spiel haben.
10. M3-Stoppmutter oben hinten in die Schwinge drücken, Haube aufschieben und mit M3 × 10 sichern.

### D. Elektronik ins Gehäuse

![Lage der Module auf der Bodenplatte](images/electronics_layout.png)

1. Module mit Schaumklebeband auf die Bodenplatte kleben. USB des ESP32 zeigt nach hinten. Der Kühlkörper darf keine Pins berühren.
2. Display in die Frontblende legen, Pins von vorn gesehen links. Bild im Fenster ausrichten und die Klammern leicht anziehen. Das Glas darf nicht spannen.
3. Drehgeber und Knopf montieren. Etwa 2 mm Abstand lassen, damit er sich drücken lässt.
4. Adern durch die Öffnungen führen, dann Schalter und DC-Buchse einsetzen.
5. Verdrahtung nach der Tabelle fertigstellen und jede Lötstelle isolieren.
6. Stromlos messen: kein Durchgang zwischen Netzteil-Plus und GND, 5 V und GND sowie 3V3 und GND.
7. Motorkabel mit einem Kabelbinder sichern, dann Blende und Bodenplatte mit acht M3 × 10 handfest anschrauben.
8. Vier Gummifüße aufkleben.

## Firmware

1. Arduino IDE und das Boardpaket `esp32` von Espressif ab Version 3.0 installieren.
2. Bibliothek `GFX Library for Arduino` von Moon On Our Nation installieren.
3. Board `ESP32C3 Dev Module` wählen, `USB CDC On Boot` auf `Enabled`.
4. Netzteil ausstecken, USB anschließen, `farbshuttler.ino` öffnen und hochladen. Das erste Kompilieren kann mehrere Minuten dauern.

## Erster Lauf

1. Motorstrom am A4988 einstellen: zwischen Trimmer und GND messen und mit etwa 0,27 V beginnen. Das sind je nach Modul grob 0,3 bis 0,5 A.
2. Zuerst ohne Flasche mit 60 U/min. Die Kurbel muss in 10 Sekunden genau 10 Umdrehungen machen.
3. Flasche einsetzen, Deckelhalter andrücken und Klettband festziehen. Immer beides verwenden.
4. Drehzahl langsam steigern. Zurückdrehen, wenn das Gerät hüpft, wandert oder klappert.
5. Nach zehn Minuten alle Schrauben nachziehen.

## Bedienung

- Drehen: Drehzahl einstellen
- Kurz drücken: starten oder sofort stoppen
- Im Stillstand eine Sekunde halten: Menü öffnen oder schließen

| Programm | Drehzahl | Laufzeit | Schnell / langsam |
| --- | --- | --- | --- |
| Thin | 300 U/min | 1:30 | 10 s / 2 s |
| Normal | 350 U/min | 2:00 | 10 s / 2 s |
| Thick | 440 U/min | 5:00 | 20 s / 2 s |

Das Programm Thick läuft mit 440 U/min und hebt die Höchstdrehzahl passend an. Das Gerät vorher am Tisch festklemmen.

Eine Mischkugel springt erst ab etwa 250 U/min. Sitzt sie in altem Bodensatz fest, vorher von Hand lösen, das schafft der Shuttler nicht.

## Fehlersuche

| Problem | Prüfen |
| --- | --- |
| Display ist weiß | Signalader oder Lötstelle, meist am Display |
| Bild steht auf dem Kopf | `DISPLAY_DREHUNG` von 1 auf 3 |
| Knopf dreht falsch herum | `DREHRICHTUNG_TAUSCHEN` auf `true` |
| Motor brummt, dreht nicht | Spulenpaare, dann Motorstrom |
| Falsche Drehzahl | MS1 und MS2 an 3V3, MS3 an GND |
| Motor bleibt bei hoher Drehzahl stehen | Langsamer oder 24-V-Netzteil |
