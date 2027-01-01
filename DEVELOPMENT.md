# ViceNights 0.27

GTA VI story mode on PS5 • VIModLoader 0.36 • VISE plugin • PedroModz (yDarkJS)

![Menu previews in English, Portuguese and Spanish](art/languages.png)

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
