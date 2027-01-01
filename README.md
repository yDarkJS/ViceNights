![ViceNights — GTA VI | PS5 | PedroModz](art/github-banner.png)

# ViceNights v0.27 — Streetwalkers: A GTA Classic | PS5

### Bringing Back a GTA Classic

> For mature audiences. PS5 offline Story Mode only.

![ViceNights multilingual menu previews](art/languages.png)

<p align="center">
  <img src="art/showcase-left.png" alt="ViceNights character artwork, left" width="16%">
  <a href="https://www.youtube.com/watch?v=0iKNQtivYbA"><img src="art/showcase.gif" alt="ViceNights gameplay demonstration - animated showcase" width="64%"></a>
  <img src="art/showcase-right.png" alt="ViceNights character artwork, right" width="16%">
</p>

[**Download v0.33 for PS5**](https://github.com/yDarkJS/ViceNights/releases/tag/v0.33) · [Watch the full showcase on YouTube](https://www.youtube.com/watch?v=0iKNQtivYbA) · [Vertical showcase](https://github.com/yDarkJS/ViceNights/releases/download/v0.27/ViceNights-Vertical-V2.mp4)

![Platform](https://img.shields.io/badge/Platform-PS5-0070D1)
![Game](https://img.shields.io/badge/Game-GTA%20VI-ff1493)
![Version](https://img.shields.io/badge/Version-0.33-ff0080)
![Language](https://img.shields.io/badge/Language-C++-00599C)
![Mode](https://img.shields.io/badge/Mode-Story%20Mode-success)

ViceNights is a gameplay modification for Grand Theft Auto VI
on PlayStation 5, inspired by a classic nighttime interaction
mechanic from previous Grand Theft Auto titles.

The project brings back that experience through dynamic NPC
interactions, cinematic camera positioning, vehicle physics
and gameplay consequences.

Designed to feel like a natural part of the game, ViceNights
uses a compact interface and contextual controls to preserve
immersion.

Created by PedroModz (yDarkJS).

## New in v0.33 — Immersion & Realism Update

- Vehicle influence: vehicle category and damage affect the invitation chance.
- Smart Privacy: surroundings influence whether an interaction can begin.
- Redesigned main menu and Settings submenu, with real-time vehicle information.
- Improved NPC detection and descriptive notifications in all three languages.

[Read the full v0.33 changelog](CHANGELOG.md). Existing v0.27 showcase footage is retained above.


---

## ✨ Features

### 🌙 Dynamic Nightlife System

- Nighttime interactions between 9 PM and 5 AM.
- Dynamic detection of nearby eligible NPCs.
- Configurable invitation acceptance probability.
- Default acceptance probability of 40%.
- Support for eligible NPCs traveling in groups.
- Temporary companion system.
- Automatic passenger dismissal.
- Improved NPC selection in crowded areas.
- Manual passenger spawning through the menu.

### 🎥 Cinematic Experience

- Fixed cinematic rear camera.
- Low-angle camera positioning.
- Vehicle suspension movement.
- Adjustable vehicle movement intensity.
- Configurable interaction duration.
- Automatic engine shutdown where supported.
- Automatic parking brake.
- Acceleration and reverse input restrictions during scenes.
- Camera restoration after completion or cancellation.
- Convertible roof privacy detection.

### 💵 Gameplay Integration

- Manual payment confirmation.
- Configurable pricing.
- Default price of $50.
- In-game bank transactions.
- Relationship consequences between Jason and Lucia.
- Passenger cancellation before payment.
- Protection against certain phone-related interruptions (incoming scripted calls may still interrupt the ride).

### 🎨 Customizable Menu

- Vice City-inspired interface.
- Embedded custom banner.
- Compact menu design.
- Adjustable interaction duration.
- Adjustable acceptance probability.
- Adjustable pricing.
- Adjustable vehicle movement.
- Passenger model selection.
- Restore default settings.

### 🌍 Language Support

- 🇺🇸 English (Default)
- 🇧🇷 Brazilian Portuguese
- 🇪🇸 Spanish

All supported languages can be selected directly
from the in-game menu.

---

## 🎮 Controls

| Control | Action |
|---------|--------|
| L1 + D-Pad Right | Open / Close ViceNights |
| D-Pad Up + Cross | Greet and invite an eligible passenger |
| Cross | Confirm and pay while parked |
| Circle | Cancel or dismiss passenger |
| D-Pad Up / Down | Navigate menu |
| D-Pad Left / Right | Change settings |
| Cross | Select menu option |
| Circle | Return / Close menu |

---

## 🌃 How to Play

1. Enter a compatible vehicle with an available passenger seat.
2. Find an eligible NPC between 9 PM and 5 AM.
3. Stop your vehicle near the NPC.
4. Use D-Pad Up and Cross to greet and invite her.
5. Wait for the passenger to enter the vehicle.
6. Drive to your preferred location.
7. Stop the vehicle.
8. Press Cross to confirm payment or Circle to cancel.
9. The cinematic sequence will begin automatically.
10. Once completed, the passenger will leave the vehicle.

NPCs may decline invitations depending on the configured
acceptance probability.

---

## 🚘 Vehicle Compatibility

| Vehicle Type | Supported |
|--------------|-----------|
| Standard cars | ✅ |
| Sports cars | ✅ |
| Supercars | ✅ |
| SUVs | ✅ |
| Pickup trucks | ✅ |
| Vans | ✅ |
| Trucks | ✅ |
| Convertibles with closed roofs | ✅ |
| Convertibles with open roofs | ❌ |
| Motorcycles | ❌ |
| Boats | ❌ |
| Jet skis | ❌ |
| Airplanes | ❌ |
| Helicopters | ❌ |

Vehicle compatibility depends on the game's vehicle
classification and passenger seat availability.

Custom vehicle packs may produce unexpected results.

---

## 📋 Requirements

- PlayStation 5
- Grand Theft Auto VI
- Story Mode
- Compatible modding environment
- VIModLoader
- VISE (Vice Script Extender)

### Target Environment

| Component | Version |
|-----------|---------|
| Platform | PlayStation 5 |
| GTA VI | 01.003.001 |
| VIModLoader | Beta 0.36 |
| ViceNights | 0.33 |

Compatibility with other game and loader versions
has not been fully verified.

---

## 📦 Installation

### Step 1 — Install Dependencies

Download and configure VIModLoader and VISE.

- [VIModLoader](https://github.com/flashierpeak/VIModLoader)
- [VISE](https://github.com/letilav0/VISE)

Make sure both dependencies are working correctly
before installing ViceNights.

### Step 2 — Download ViceNights

Download the latest release from the Releases section
of this repository.

Extract the ZIP archive.

### Step 3 — Install the Plugin

Copy ViceNights.asi into the following directory on your PS5.

    /data/GTAVI-MODS/VISE/plugins/

Depending on your file manager, the same installation
directory may appear under the following path.

    /user/data/GTAVI-MODS/VISE/plugins/

The resulting installation should contain the following files.

    GTAVI-MODS/
    └── VISE/
        └── plugins/
            ├── vise-luau.asi
            └── ViceNights.asi

Keep your existing VISE installation intact.

No additional ViceNights textures, CSV files or configuration
folders are required. The menu artwork is embedded directly
in the plugin.

### Step 4 — Launch the Game

1. Enable VIModLoader and VISE.
2. Launch GTA VI.
3. Enter Story Mode.
4. Press L1 + D-Pad Right to open ViceNights.

### Updating

Simply replace the existing ViceNights.asi file
with the latest version.

Avoid installing multiple copies of the plugin.

---

## 🛠️ Developer Information

ViceNights is distributed with its source code to encourage
community contributions, improvements and custom builds.

Developers are welcome to explore the project, improve
existing features and contribute new functionality.

### Technologies

- C++20
- Microsoft Visual Studio 2022
- Windows SDK
- ViceHook SDK
- VISE Plugin API
- GTA VI Native Functions
- GDI+ (development and menu preview tests)

### Build Instructions

Install Visual Studio 2022 Build Tools with the Desktop
development with C++ workload and Windows SDK.

Open PowerShell inside the source directory.

Build the plugin.

    .\build.cmd

Build and run local tests.

    .\build.cmd test

The compiled plugin will be available at:

    build/ViceNights.asi

---

## 🎬 Animation Bridge

ViceNights includes an experimental source-level animation
extension interface for developers interested in implementing
custom animation systems.

The default implementation uses cinematic camera positioning
and vehicle physics.

Developers can integrate their own animation framework
through the following file.

    src/animation.h

### Available Callbacks

| Callback | Purpose |
|----------|---------|
| begin() | Initialize custom animation playback |
| update() | Update animation progress |
| finish() | Complete or interrupt playback |

The interface provides access to the driver, passenger,
vehicle and interaction duration.

A simulated implementation example is available in:

    tests/privacy_test.cpp

Custom animations are not included in the default release.

Contributors interested in animation development are
especially welcome.

---

## 📚 Libraries, SDKs & Credits

This project uses or incorporates resources from the
following community projects.

### VIModLoader

PlayStation 5 mod loading environment.

https://github.com/flashierpeak/VIModLoader

### VISE

Plugin interface and native invocation support.

https://github.com/letilav0/VISE

### ViceHook

SDK types, imports and native calling interfaces.

https://github.com/0x000NULL/vicehook

### OStimGTA

Native function wrappers used in the development
of ViceNights.

https://github.com/charleskleinman/OStimGTA

### Kerosene

NPC catalog references, model identification and
relationship system references.

https://github.com/ACDevkit/Kerosene

All respective credits belong to their original authors.

Third-party license notices are included in the
licenses directory. The OStimGTA wrappers are covered by GPL-3.0.

---

## ⚠️ Known Limitations

- Custom character animations are not included.
- Some scripted phone calls may interrupt interactions.
- Certain mission-related NPCs cannot be invited.
- Some NPC groups may prevent temporary membership.
- Vehicle classification depends on the game metadata.
- Camera positioning may vary depending on terrain
  and vehicle dimensions.
- Settings are currently stored for the active session.
- Future game updates may require compatibility changes.

---

## 🤝 Contributing

Community contributions are welcome!

Possible areas for improvement include:

- Custom animation framework integration.
- Additional cinematic camera presets.
- Improved NPC behavior.
- Enhanced vehicle compatibility.
- Persistent configuration files.
- Additional language translations.
- Audio and environmental improvements.
- Performance optimizations.

Feel free to fork the repository, experiment with
the source code and submit pull requests.

Please include your game version, loader version
and reproduction steps when reporting issues.

---

## ⚠️ Disclaimer

ViceNights is intended exclusively for offline
Story Mode gameplay.

This project is an unofficial community modification
and is not affiliated with Rockstar Games, Take-Two
Interactive or Sony Interactive Entertainment.

Always back up your save files before installing mods.

Use at your own risk.

---

## ❤️ Author

**PedroModz — yDarkJS**

Developed for the GTA VI modding community.

## License

ViceNights is distributed under the GNU General Public License v3.0. See [LICENSE](LICENSE). The included third-party materials retain their individual copyright and license notices in [licenses/](licenses/). See [developer notes and version history](DEVELOPMENT.md).

Made with passion for the classic Grand Theft Auto experience.