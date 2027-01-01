# ViceNights 0.33

GTA VI story mode on PS5 • VIModLoader 0.36 • VISE plugin • PedroModz (yDarkJS)

![Menu previews in English, Portuguese and Spanish](art/languages.png)

## Changes in 0.33

The search now checks seven follower positions. An ambient group flag alone no longer disqualifies a passenger when the game provides no existing script group. If the leader is unavailable, the plugin requires a verified follower slot and another member to identify the group for restoration. The driver group must still be confirmed before boarding.

The previous generic group message now distinguishes a leader, protected group, existing driver group and unconfirmed membership. Group leaders and protected groups remain excluded. The probability, payment and privacy systems are unchanged.

## Changes in 0.32

When the focused NPC cannot be invited, the search also checks the first two follower slots in that group. A valid group index and a confirmed membership flag can now establish membership while the individual group query catches up. The mod leaves leaders and protected groups intact. The existing model list and 10 m distance limit still apply.

If no eligible passenger is found, two extra scans run 180 ms apart. The acceptance roll runs once, only after selection. The closest relevant rejected candidate can now trigger a specific message for a group restriction, unsupported model, mission or combat/fleeing state.

## Changes in 0.31

The main menu contains the mod switch, duration, price, vehicle influence, privacy and sway. Choose Settings with Cross or Right for passenger spawning, base chance, language and reset. Circle returns to the main menu, then closes it. Restore defaults keeps the chosen language.

Both pages display the current vehicle modifier and the final acceptance chance for a new invitation. Green indicates an increase and pink a decrease. A damage penalty is itemized when active. With influence off or the base fixed at 0% or 100%, the vehicle modifier is shown for reference only. Vehicle details refresh approximately every 400 ms while the menu is open.

## Changes in 0.30

Both settings default to On. Toggle them independently in the menu with Left or Right. Restore defaults enables both. Settings last for the session.

**Car influence** adjusts the base chance at invitation time. A base of 0 or 100 remains absolute. Selected executive sedans gain 10 percentage points and selected luxury SUVs gain 15. Sports and super classes gain 20 and 30 points. Industrial and commercial classes lose 15. Body health below 500 or engine health below 400 subtracts 25 points once, stacking with the class adjustment. The result stays between 0 and 100. Model and class mappings are estimates, particularly for replacement vehicles. Edit the premium list in `src/observers.h`.

**Smart privacy** replaces the payment action with a warning when the spot is exposed. Move elsewhere or wait for the area to clear, then press Cross again. Circle still dismisses the passenger. Monitoring stops once payment succeeds. No wanted level is added.

- The mod checks nearby people while parked about every 400 ms and again on confirmation. It ignores the two participants and other occupants of their car.
- Police within 18 m, pedestrians within 5 m, people facing the car within 12 m and moving traffic with occupants within 8 m can block payment. Vertical separation above 3.5 m is ignored. Visibility is checked when the line-of-sight native is available.
- Results depend on native availability and the game's nearby pedestrian list. Empty vehicles do not count as witnesses. The existing convertible roof check remains independent.

## Changes in 0.27

Only motorcycles, boats, jet skis, planes and helicopters are excluded by type. Trucks, pickups and vans are eligible. A free passenger seat and all existing boarding and convertible roof rules still apply. The filter checks model metadata and vehicle classes when available. Unclassified types are allowed. Modded vehicles can be misclassified. See `src/passenger_car.h`.

## Changes in 0.24

The fixed camera now sits lower and closer to the rear centerline to reduce the view through side windows. Its horizontal distance stays near 6.24 m. The initial placement accounts for the vehicle's longitudinal slope. Window visibility still varies with vehicle geometry and terrain.

## Changes in 0.23

Close the convertible roof before inviting. If the roof is open or moving, try the greeting again after it closes. If you open it during the drive, closing it restores the payment prompt while parked. No charge occurs while the prompt is blocked. Vehicles without a readable roof state retain previous behavior.

### Custom animation builds

Edit the three methods of `vn::AnimationAdapter` in `src/animation.h` and rebuild. This is a source interface. The stock plugin has no animation assets, external loader or new runtime dependencies.

- `begin(scene)` runs once after payment and camera setup. The scene contains the driver, passenger, vehicle and duration in milliseconds. Return true to replace the vehicle rocking for this scene. Return false to use the configured stock motion.
- `update(scene, elapsedMs)` runs on valid scene ticks. Use elapsed time because ticks can be skipped. Keep callbacks nonblocking on the game thread.
- `finish(scene, completed)` runs once for an active adapter when the scene ends or is interrupted. Check handles before touching entities and clean up resources owned by your adapter. Leave camera, controls, payment, parking and group cleanup to ViceNights.

See `tests/privacy_test.cpp` for a minimal working callback example with simulated handles. Real animation assets and playback must be supplied by the custom build.

## Changes in 0.22

After successful payment, the plugin suppresses acceleration and reverse during the scene. Where supported, it applies the handbrake and turns off the engine. On completion or cancellation it restores the previous brake setting and restores ignition if the original driver is still at the wheel. Driving before confirmation remains available.

## Changes in 0.21

Invitations prioritize the focused eligible pedestrian. When the focus is unsuitable, the mod looks for a nearby eligible passenger within 10 m. Only one invitation is rolled. A refusal ends the attempt.

After acceptance, a regular group member can join the driver temporarily. The mod attempts to restore her previous group if the same leader is still present and she has not joined another group. Leaders, protected groups and mission characters are excluded from transfers.

## Changes in 0.20

Drive away as soon as the passenger sits down. The payment prompt can appear later, once you stop. Release Cross and press it again to confirm.

During detected phone use, ViceNights suspends confirmation and dismissal and waits for the passenger group to settle. This does not block incoming story calls. The game can still interrupt a ride or remove a passenger.

## Install

Close the game. Extract ViceNights.asi from the release ZIP into
`/user/data/GTAVI-MODS/VISE/plugins/`, replacing the previous copy. Keep your existing VISE files. Only one copy of ViceNights should be active. The banner is embedded.

Test with a backup save. Completing a scene can change story relationship progress. Starting a scene debits the selected in-game bank amount. Canceling after payment does not issue a refund.

## Controls

| Action | PlayStation controller |
| --- | --- |
| Open or close settings | L1 + Right |
| Select a row | Up or Down |
| Change a value | Left or Right |
| Change language | Language / Idioma, then Left or Right |
| Invite while parked with a free passenger seat | Up + Cross, 21:00–05:00 |
| Confirm payment after boarding | Release the buttons, then press Cross while stopped |
| Cancel, dismiss or go back | Circle |

English is the startup default. Brazilian Portuguese and Spanish are available immediately. Settings are session-only. Restore defaults keeps the current language. Acceptance starts at 40% and applies to eligible NPCs. The game must confirm group membership before boarding.

## Build from source

Install Visual Studio 2022 Build Tools with Desktop development with C++ and a Windows SDK. Run these commands from the project root in PowerShell.

```powershell
.\build.cmd
.\build.cmd test
```

The x64 plugin is written to `build/ViceNights.asi`. The test command also runs the local simulations and renders three menu previews under `build/`. No console connection is required to compile. These tests cannot verify NPC behavior or the console renderer.

## Contribute

- Edit `src/language.h` for translations. Preserve the order EN, PT-BR, ES and all format specifiers.
- See `src/menu.h`, `src/ui.h` and `src/notice.h` for controls and drawing.
- The tick callback in `src/ViceNights.cpp` coordinates boarding, payments, camera, relationship and cleanup. Helper headers are compiled together in that translation unit.
- `src/pixels.h` contains the embedded 480 × 148 banner. The original preview texture is in `art/banner.png`.
- Include your loader version, game build, steps and expected behavior when reporting an issue. Keep personal saves and console logs with private information out of commits.

## Third-party materials

The supplied source includes the following dependencies and notices. Keep their licenses with the project.

- [OStimGTA](https://github.com/charleskleinman/OStimGTA) — native wrappers in sdk/natives.h. See [GNU GPL v3](licenses/OStimGTA.txt).
- [ViceHook](https://github.com/0x000NULL/vicehook) — SDK types, imports and native calling interface. See [MIT notice](licenses/ViceHook.txt).
- [VISE](https://github.com/letilav0/VISE) — public C interface in sdk/vise036.h. See [MIT notice](licenses/VISE.txt).
- [Kerosene](https://github.com/ACDevkit/Kerosene) — pedestrian catalog used to derive model IDs and relationship reference. See [MIT notice](licenses/Kerosene.txt).

[Loader project](https://github.com/flashierpeak/VIModLoader)
