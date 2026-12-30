# OpenPaintShaker build guide

[Deutsche Fassung](BAUANLEITUNG_DE.md)

## Safety first

- Keep fingers, hair and cables away from the rocker and crank. Never run it without the hood.
- Switch off before you change the bottle. Close the cap tightly.
- Use a closed, ready-made low-voltage power supply only. Never bring mains voltage into this housing.
- Never connect USB and the power supply at the same time once the LM2596 is installed. This can damage the ESP32 or your computer.
- The shaker is tall and light. Stand it on a flat, non-slip surface. Above 400 rpm clamp it to the table, and do not hold it by hand.
- Stay with it while it runs. Check bushings and screws for cracks and play regularly.
- This is a hobby project without any certification. Build and use it at your own risk.

## Printed parts

![All printed parts](images/printed_parts.png)

PLA works. PETG is the better choice for the stand, because the motor gets warm. The STL files already lie the right way on the bed, so do not rotate them.

| File | Qty | Walls | Infill | Filament |
| --- | --- | --- | --- | --- |
| gehaeuse (housing) | 1 | 4 | 25 % | 187 g |
| staender (stand) | 1 | 4 | 25 % | 133 g |
| bodenplatte (base plate) | 1 | 4 | 25 % | 48 g |
| schwinge (rocker) | 1 | 5 | 40 % | 48 g |
| kurbelscheibe (crank disc) | 1 | 5 | 60 % | 30 g |
| haube (hood) | 1 | 3 | 25 % | 19 g |
| frontblende\_balken (front panel) | 1 | 4 | 30 % | 17 g |
| deckelhalter (cap holder) | 1 | 5 | 50 % | 8 g |
| encoderknopf (encoder knob) | 1 | 4 | 40 % | 5 g |
| drehknopf (clamp knob) | 1 | 5 | 60 % | 3 g |
| lagerbuchse\_gross (large bushing) | 3 | 5 | 100 % | small |
| lagerbuchse\_klein (small bushing) | 1 | 5 | 100 % | small |
| displayklammer\_balken (display clip) | 2 | 4 | 100 % | small |

- Print the front panel, one large bushing and the crank disc first. Test the display, a 608 bearing and the motor shaft in them before you start the big parts.
- Turn on elephant foot compensation. A squashed first layer makes the fits too tight.
- The folder for the round 1.28" display holds a different front panel and clips. The base version uses the 2.25" bar display.

## Parts to buy

### Hardware

| Part | Qty | Used for |
| --- | --- | --- |
| M3 × 10 socket head screw (ISO 4762) | 17 | Motor, front panel, display clips, base plate, hood |
| M3 × 20 socket head screw (ISO 4762) | 6 | Stand, crank clamp, clamp knob |
| M3 × 8 set screw (DIN 913) | 1 | Encoder knob |
| M3 lock nut (DIN 985) | 5 | Stand, hood |
| M3 nut | 3 | Crank clamp, cap holder |
| M5 × 35 hex head screw, full thread (ISO 4017) | 2 | Bearing axles |
| M5 lock nut (DIN 985) | 2 | Bearing axles |
| M5 washer | 2 | Bearing axles |
| 608 ball bearing (8 × 22 × 7 mm) | 2 | Crank and slot |
| Self-adhesive rubber foot, 12 × 4 mm | 4 | Base |
| Hook-and-loop strap | 1 | Holds the bottle |

### Electronics

| Part | Qty | Notes |
| --- | --- | --- |
| NEMA17 stepper, 1.8° | 1 | Body up to 48 mm, 5 mm shaft with a flat, 20 to 24 mm long from the flange |
| ESP32-C3 Super Mini | 1 |  |
| A4988 driver module with heatsink | 1 |  |
| 2.25" ST7789 display, 76 × 284 px, SPI | 1 | Board 73.2 × 21.1 mm |
| Rotary encoder with push button (KY-040) | 1 | M7 thread, 6 mm shaft |
| LM2596 step-down module, adjustable | 1 | 43.6 × 21 mm, set to 5.0 V |
| KCD1 rocker switch | 1 | Cutout about 19 × 13 mm, low voltage side only |
| DC panel socket 5.5 × 2.1 mm | 1 | 11 mm hole |
| Power supply, 12 to 24 V DC, 2 A or more | 1 | Centre pin positive. 24 V gives more torque at high speed |
| Electrolytic capacitor 100 µF, 35 V | 1 | Protects the A4988, do not leave it out |
| Resistor 10 kΩ | 1 | Keeps the driver off during start-up |
| Schottky diode 1N5819 | 1 | 1N4001 also works |
| Wire 0.14 mm² and 0.5 mm² | 1 set | Signals, and power and motor |
| Heat-shrink tube, cable ties, 1 mm foam tape | 1 set |  |
| USB-C data cable | 1 | For programming |

Tools: 1.5 and 2.5 mm hex keys, two 8 mm wrenches, soldering iron, multimeter.

## Wiring

[![Wiring diagram](../wiring/wiring_diagram.png)](../wiring/wiring_diagram.svg)

Solder the wires straight to the module pins, about 20 cm each. All GND points belong together.

| From | To |
| --- | --- |
| Display VCC, GND | ESP32 3V3, GND |
| Display SCL, SDA | GPIO10, GPIO7 |
| Display RST, DC, CS | GPIO21, GPIO1, GPIO0 |
| Display BL | GND. If the screen stays dark, use 3V3 |
| Encoder +, GND | ESP32 3V3 (not 5 V), GND |
| Encoder CLK, DT, SW | GPIO3, GPIO5, GPIO20 |
| A4988 STEP, ENABLE | GPIO4, GPIO6 |
| 10 kΩ resistor | Between ENABLE and 3V3 |
| A4988 VDD, MS1, MS2 | 3V3 |
| A4988 MS3, DIR, both GND | GND |
| A4988 RESET | SLEEP (bridge the two pins) |
| Motor coil A, coil B | 1A and 1B, 2A and 2B |
| Socket centre pin | Switch, then A4988 VMOT and LM2596 IN+ |
| Socket outer contact | GND and LM2596 IN− |
| 100 µF capacitor | Directly at VMOT and GND, minus stripe to GND |
| LM2596 OUT+ | Diode, then ESP32 5V. The ring faces the ESP32 |
| LM2596 OUT− | GND |

The two wires of one motor coil have continuity with each other. Find the pairs with a multimeter, wire colours differ.

## Assembly

![Exploded view](images/exploded_view.png)

### A. Test the electronics on the bench

1. Solder display and encoder to the ESP32. Leave the power supply unplugged.
2. Connect USB and upload the firmware (see below). The display should show the start screen, and the knob should change the speed.
3. Unplug USB.
4. Connect only the LM2596 to the power supply and turn its trimmer until the output reads 5.0 V. Do this before the ESP32 is connected. Too much voltage destroys it.

### B. Stand and motor

1. Push four M3 lock nuts into the side pockets of the housing uprights.
2. Press one M5 lock nut into the deep hex pocket at the top rear of the stand.
3. Fix the motor from behind with four M3 × 10. The plug points up.
4. Slide the stand onto the housing and fix it with four M3 × 20.
5. Lead the motor cable through the hole below the motor into the housing.

### C. Crank and rocker

![Crank, bearing and rocker](images/mechanism.png)

1. Put an M3 nut into the slot of the crank disc and an M5 × 35 into its hex pocket. Start the M3 × 20 clamp screw a few turns.
2. Push the disc onto the shaft until it sticks out about 1 mm at the front. The clamp screw must face the flat of the shaft.
3. Turn the disc until the clamp screw points left. Tighten it through the side hole with a straight 2.5 mm hex key. Turn the disc by hand: nothing may rub.
4. Press one 608 bearing into the rocker from the front. Push on the outer ring only.
5. Fit an M3 nut and M3 × 20 into the clamp knob. Lay the second M3 nut into the long groove of the rocker and screw on the cap holder.
6. Put a washer, a large bushing and the second 608 on the other M5 × 35. Pass it through the slot from the front and add the second large bushing from behind.
7. Put the third large bushing on the crank pin, flange towards the disc. Set the rocker in place and screw the upper axle into the nut in the stand.
8. Close the lower axle with the small bushing, washer and M5 lock nut. Tighten both axles by hand only, since they clamp on plastic.
9. Turn the crank ten full turns by hand. The rocker should move freely with about 0.5 mm side play.
10. Press an M3 lock nut into the top rear of the rocker, slide on the hood and fix it with an M3 × 10.

### D. Electronics into the housing

![Position of the modules on the base plate](images/electronics_layout.png)

1. Stick the modules to the base plate with foam tape. The USB socket of the ESP32 faces the rear. The heatsink must not touch any pins.
2. Lay the display into the front panel, pins to the left when seen from the front. Centre the picture in the window and fix the clips gently. The glass must not be under tension.
3. Mount the encoder and its knob. Leave about 2 mm gap so that it can be pressed.
4. Feed the wires through the openings, then fit switch and DC socket.
5. Finish the wiring as listed above and insulate every joint.
6. Unplugged, check with a multimeter: no continuity between supply plus and GND, 5 V and GND, or 3V3 and GND.
7. Fix the motor cable with a cable tie, then screw on front panel and base plate with eight M3 × 10. Hand-tight is enough.
8. Stick on the four rubber feet.

## Firmware

1. Install the Arduino IDE and the board package `esp32` by Espressif, version 3.0 or newer.
2. Install the library `GFX Library for Arduino` by Moon On Our Nation.
3. Select the board `ESP32C3 Dev Module` and set `USB CDC On Boot` to `Enabled`.
4. Unplug the power supply, connect USB, open `farbshuttler.ino` and upload. The first compile can take several minutes.

## First run

1. Set the motor current on the A4988. Measure between the trimmer and GND and start at about 0.27 V. This is roughly 0.3 to 0.5 A, depending on the module.
2. Run without a bottle at 60 rpm first. The crank must make exactly 10 turns in 10 seconds.
3. Add a bottle, press the cap holder onto the cap and tighten the strap. Always use both.
4. Increase the speed slowly. Reduce it if the shaker hops, walks or rattles.
5. Retighten all screws after ten minutes.

## Operation

- Turn: set the speed
- Short press: start, or stop at once
- Hold for one second while stopped: open or close the menu

| Preset | Speed | Run time | Fast / slow phase |
| --- | --- | --- | --- |
| Thin | 300 rpm | 1:30 | 10 s / 2 s |
| Normal | 350 rpm | 2:00 | 10 s / 2 s |
| Thick | 440 rpm | 5:00 | 20 s / 2 s |

The Thick preset runs at 440 rpm and raises the speed limit to match. Clamp the shaker to the table before you use it.

A mixing ball only starts to jump above roughly 250 rpm. If it is stuck in old, settled paint, loosen it by hand first, because the shaker cannot free it.

## Troubleshooting

| Problem | Check |
| --- | --- |
| Display is white | A signal wire or solder joint, mostly at the display |
| Picture is upside down | Change `DISPLAY_DREHUNG` from 1 to 3 |
| Knob works the wrong way round | Set `DREHRICHTUNG_TAUSCHEN` to `true` |
| Motor hums but does not turn | Coil pairs, then the motor current |
| Crank turns at the wrong speed | MS1 and MS2 to 3V3, MS3 to GND |
| Motor stalls at high speed | Lower speed, or a 24 V supply |
