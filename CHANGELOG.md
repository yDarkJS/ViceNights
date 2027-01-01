# ViceNights v0.33 — Immersion & Realism Update

This update introduces new gameplay mechanics, smarter passenger detection and a redesigned menu, bringing more depth and realism to nighttime interactions in Vice City.

## 🚘 Vehicle Influence System

Your vehicle now affects the probability of an invitation being accepted.

- Executive sedans receive a 10 percentage-point bonus.
- Luxury SUVs receive a 15 percentage-point bonus.
- Sports cars receive a 20 percentage-point bonus.
- Supercars receive a 30 percentage-point bonus.
- Industrial and commercial vehicles receive a 15 percentage-point penalty.
- Heavily damaged vehicles receive an additional 25 percentage-point penalty.
- Vehicle influence can be enabled or disabled through the menu.

The default acceptance probability remains at 40%. Setting the base probability to 0% or 100% overrides vehicle modifiers.

## 👁️ Smart Privacy System

Passengers consider their surroundings before allowing an interaction to begin. The system checks nearby pedestrians, NPCs facing the vehicle, nearby police officers, moving traffic, line of sight and environmental obstacles. If the location is too exposed, the passenger requests a more private location. The player can continue driving until a suitable location is found, without losing the passenger or being charged. Smart Privacy can be disabled independently in the menu.

## 🎨 Redesigned Menu

**Main Menu:** ViceNights (Enable / Disable), Duration, Price, Car Influence, Smart Privacy, Car Sway, Settings.

**Settings:** Spawn Passenger, Base Acceptance Chance, Language, Restore Defaults.

The compact interface and original ViceNights visual identity have been preserved.

## 📊 Real-Time Vehicle Information

- Current vehicle category.
- Vehicle acceptance bonus or penalty.
- Additional vehicle damage penalties.
- Base and final acceptance probability.
- Color-coded probability indicators.
- Automatic updates when switching vehicles.

## 🧠 Improved NPC Detection

- Improved passenger detection in crowded areas and NPCs walking in groups.
- Expanded group member scanning and improved temporary companion management.
- Additional detection attempts when nearby NPCs are not immediately identified.
- More reliable passenger selection when multiple pedestrians are nearby.
- Improved handling of incomplete NPC group information.

## 💬 Improved Notifications

Added more descriptive notifications for unsuitable locations, nearby police presence, excessive traffic, protected NPC groups, group leaders, unsupported NPC models, mission-related NPCs, and NPCs fleeing or engaged in combat.

## 🌍 Localization

All new features, menu options and notifications are available in English, Brazilian Portuguese and Spanish. English remains the default language.

## 📦 Updating from v0.27

Close the game and replace your existing `ViceNights.asi` with the latest version in:

`/data/GTAVI-MODS/VISE/plugins/`

No additional files or new dependencies are required.

## Requirements

- Grand Theft Auto VI — offline Story Mode
- PlayStation 5
- VIModLoader
- VISE

## 🛠️ Open Source

The updated source code is included in this release under GPL-3.0. Community contributions, improvements and custom animation integrations are welcome.

---

Created by PedroModz (yDarkJS)
