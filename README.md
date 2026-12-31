# TDB Bike Life

Bike life for GTA 6 story mode on PC, by The Don Bro: wheelies, tricks, custom bikes and real engine sounds.

**[Download the latest version](https://github.com/TheDonBro/TDBBikeLife/releases/latest)**

For game build 1.0.2.1. Offline only.

## What you get
- **Wheelie tricks and motocross tricks** in the air, on the B button and d-pad
- **Bike Life Wheelie and Bike Life Hooligan** handling, one click on the bike you are on
- **Seven custom bikes:** Yamaha YZ450F Supermoto, Suzuki RMZ 250, two Ducati V4s, two 450 quads and the NRG moped
- **Real engine sounds** you can pick for each custom bike, and add your own
- **2-stroke engine** for the Sanchez, Manchez, Cliffhanger, Street Blazer and RMZ 250
- **Vehicle spawner and My Garage**, plus weather and time

## Install
**ViceHook** (VODKA, VIctory Bogdy and most others)
1. Install [ViceHook](https://github.com/0x000NULL/vicehook/releases/latest) 0.29.2 or newer.
2. Put `TDBBikeLife.asi` and the `TDBBikeLife` folder in the same mods folder as `ViceHook.dll`.

**VISE**
1. Install [VISE](https://github.com/letilav0/VISE/releases/latest). It has its own ViceHook, so don't add another.
2. Put `TDBBikeLife.asi` and the `TDBBikeLife` folder in VISE's plugins folder.

Start the game and open the menu with **F1**, or **RB + X** on a pad.

**Updating from 1.2 or newer:** just replace `TDBBikeLife.asi`.

## Problems
Open an issue with `ViceHook.log` (`vise.log` on VISE) and `TDBBikeLife\bikes.log`. Say which launcher you use, its version, and which other mods you have in.

## Building
- Visual Studio (C++20), x64, Release, built as a DLL and renamed to `TDBBikeLife.asi`
- Link against `ViceHook.lib` from https://github.com/0x000NULL/vicehook
- `main.cpp` is the mod. The other `.h` files are the ViceHook SDK, vehicle list and natives.

## Credits
The bikes were converted from mods by their original authors. Everyone is in [CREDITS.txt](CREDITS.txt), and licences are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Free, fan-made, and not made or endorsed by Rockstar Games or Take-Two Interactive.

[YouTube](https://www.youtube.com/@TheDonBro) | [TikTok](https://www.tiktok.com/@TheDonBro) | [Instagram](https://www.instagram.com/thedonbroo)
