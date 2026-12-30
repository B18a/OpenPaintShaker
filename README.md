# OpenPaintShaker

A 3D-printed, motorized shaker for miniature paints. A NEMA17 stepper drives a crank and rocker that moves one bottle 30 mm up and down. An ESP32-C3 controls speed, run time and interval mode with a small display and one knob.

OpenPaintShaker is an open project: all files are public, free to build, modify and share for non-commercial use.

![OpenPaintShaker](docs/images/overview.png)

The pictures are renderings of the CAD model.

## Features

- Holds 17/18 ml dropper bottles and Citadel pots, about 24 to 36 mm in diameter and 42 to 84 mm tall
- 60 to 400 rpm by default, up to 600 rpm can be unlocked in the menu
- Presets for thin, normal and thick paint, settings are saved
- Runs on two standard 608 ball bearings
- All electronics sit inside the housing
- Designed to print without supports, about 510 g of filament
- Footprint about 128 × 132 mm, height about 31.5 cm

## Safety

- Keep fingers, hair and cables away from the moving parts. Never run it without the hood.
- Stay with it while it runs. Clamp it to the table above 400 rpm, which includes the Thick preset (440 rpm).
- Use a closed, ready-made low-voltage power supply only, never mains voltage inside the housing.
- Never connect USB and the power supply at the same time once the LM2596 is installed.
- This is a hobby project without any certification. Build and use it at your own risk.

## Build it

Follow the [build guide](docs/BUILD_GUIDE.md) ([Deutsch](docs/BAUANLEITUNG_DE.md)). It has the parts list, print settings, wiring, assembly, firmware upload and troubleshooting.

| Folder | Contents |
| --- | --- |
| `cad/stl` | Print files, already lying the right way on the bed |
| `cad/step` | Editable CAD files of every printed part, and the complete assembly |
| `firmware/farbshuttler` | Arduino sketch for the ESP32-C3 |
| `wiring` | Wiring diagram in English and German |
| `docs` | Build guide and pictures |

File names are in German. The build guide lists the English name of each part.

## Status

| Configuration | State |
| --- | --- |
| 2.25" ST7789 bar display, 12 V supply | Built and running |
| 24 V supply | Designed for it, not tested yet |
| Round 1.28" GC9A01 display | Files included, not tested yet |

Reports from your own build are welcome.

## Contributing

Remixes, fixes and holders for other bottles are welcome. Open an issue or a pull request, and add a photo of your build if you can.

## License

You may build, modify and share OpenPaintShaker, but not sell it.

- 3D files, wiring diagrams, pictures and documentation: [CC BY-NC-SA 4.0](LICENSE)
- Firmware: [PolyForm Noncommercial License 1.0.0](firmware/farbshuttler/LICENSE)

Credit: OpenPaintShaker by B18a.
