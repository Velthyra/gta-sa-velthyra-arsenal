# Velthyra Arsenal

![Version](https://img.shields.io/badge/version-1.0.0-2ecc71?style=for-the-badge)
![Platform](https://img.shields.io/badge/platform-windows-0078d4?style=for-the-badge)
![GTA San Andreas](https://img.shields.io/badge/gta%20san%20andreas-us%201.0-4a9eff?style=for-the-badge)
![Type](https://img.shields.io/badge/type-asi%20plugin-f0a030?style=for-the-badge)
![CLEO](https://img.shields.io/badge/cleo-not%20required-7b61ff?style=for-the-badge)
[![License](https://img.shields.io/badge/license-mit%20%2B%20closed%20core-555555?style=for-the-badge)](#license)

**English** | [Türkçe](README-tr.md)

Velthyra Arsenal is an ASI plugin that lets CJ carry every weapon at once in GTA San Andreas.

In the original game each weapon type has a single slot. Picking up an AK-47 throws away your M4, and picking up a Tec-9 throws away your Micro Uzi. With this plugin they no longer replace each other. You keep all of them, each with its own ammo.

> Verified version: GTA San Andreas 1.0 US. On any other version the plugin changes nothing and stays off.

## Features

- **Carry everything.** Weapons of the same type stay with you together.
- **Same controls.** Switch with the mouse wheel or your usual weapon keys. There is nothing new to learn.
- **Separate ammo.** The M4 and the AK-47 no longer share bullets.
- **Automatic replacement.** When a weapon runs dry, the next one of the same type takes its place.
- **Smooth pickups.** Walk over a weapon to take it. The gun in your hand does not change.
- **Saved with your game.** Extra weapons are stored next to your save file and come back when you load it.
- **Mission aware.** Written to handle missions, cutscenes and rampages that take your weapons and give them back.
- **No extra dependencies.** CLEO is not required.

## Supported weapons

| Type | Weapons you can carry together |
| --- | --- |
| Melee | Golf club, nightstick, knife, baseball bat, shovel, pool cue, katana, chainsaw |
| Handguns | 9mm, silenced 9mm, Desert Eagle |
| Shotguns | Shotgun, sawn-off shotgun, combat shotgun |
| Submachine guns | Micro Uzi, MP5, Tec-9 |
| Assault rifles | AK-47, M4 |
| Rifles | Country rifle, sniper rifle |
| Heavy weapons | Rocket launcher, heat-seeking launcher, flamethrower, minigun |
| Thrown | Grenades, tear gas, Molotov cocktails, satchel charges |
| Equipment | Spray can, fire extinguisher, camera |

Fists, brass knuckles, gifts, goggles, the parachute and the detonator work exactly as in the original game.

## Requirements

- GTA San Andreas 1.0 US
- An ASI loader

## Installation

1. Open the [`hazir`](hazir) folder, which holds the ready-to-use files.
2. Copy `VelthyraArsenal.asi` and `VelthyraArsenal.ini` into your game folder, next to `gta_sa.exe`.
3. Start the game.

To uninstall, delete those two files.

## Configuration

Open `VelthyraArsenal.ini` with any text editor.

| Setting | Value | Result |
| --- | --- | --- |
| `OtomatikAl` (auto pickup) | `1` | Weapons on the ground are taken as you walk over them. This is the default. |
| `OtomatikAl` (auto pickup) | `0` | Original behaviour. If the slot is busy you press TAB to take the weapon. |

Restart the game after changing it.

## Troubleshooting

The plugin writes `VelthyraArsenal.log` into the game folder each time the game starts.

| What you see | What it means |
| --- | --- |
| `Velthyra Arsenal etkin` | The plugin is running. |
| A line starting with `HATA: oyun surumu` | Your game version is not supported, or another mod has changed the same part of the game. |
| No log file | The plugin was not loaded. Check your ASI loader and that the files are next to `gta_sa.exe`. |

## Good to know

- You lose your weapons when you are wasted or busted, following the normal rules of the game.
- Extra weapons are kept in a small file ending in `.velthyra` next to your save. If you move a save to another computer, move that file too.
- The plugin is made for single player. It is written to turn itself off on SA-MP servers, but this has not been tested on a live server.

## Building from source

You need Windows and Visual Studio 2026 with the C++ desktop tools. Run `derle.bat` and the result appears in the `build` folder.

```text
src/     weapon logic, open source
lib/     engine.lib, the precompiled part that talks to the game
hazir/   ready-to-use plugin
```

All of the weapon logic is in `src`. The part that connects to the game is closed source and comes precompiled as `lib/engine.lib`. Its interface is in [`src/engine.h`](src/engine.h).

## License

- `src` and the rest of the project are under the [MIT License](LICENSE).
- `lib/engine.lib`, including its code inside the ready-to-use plugin, is not covered by MIT. Its terms are in [`lib/LICENSE.txt`](lib/LICENSE.txt). In short, you may use and share it unmodified in free projects based on this one, but not reverse engineer or sell it.

This project is not affiliated with Rockstar Games and contains no game files.
