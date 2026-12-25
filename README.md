# DQV Recompiled Debug Addon

Adds a **Cheats** page to Dragon Quest V with battle invincibility, encounter controls, EXP and gold multipliers, currency, recovery and item actions. The overlay targets
[GoldieLeGenie/DQV-Recompiled 1.0](https://github.com/GoldieLeGenie/DQV-Recompiled/tree/1.0),
commit `ee9d9b4a9e2863a59aa6daf86cb5be1151f21c2c`.

**[Download DQV-Recompiled-Debug-Addon for 1.0](https://github.com/OMGitsMatt45/DQV-Recompiled-Debug-Addon/releases/download/1.0/DQV-Recompiled-Debug-Addon-for-1.0.zip)** · Source addon for Windows. Use your own European DS ROM. Back up your saves before installing.

## Install and build on Windows

1. Extract the [upstream 1.0 source ZIP](https://github.com/GoldieLeGenie/DQV-Recompiled/archive/refs/tags/1.0.zip)
   into a fresh folder. It should contain `build.bat`, `build.ps1`, `game`, and
   `native`.
2. Open the extracted addon folder. Copy `CMakeLists.txt` and the `game`,
   `native`, `tests`, and `docs` folders into the upstream folder. Merge the
   folders and replace the specified files. Keep the upstream `build.bat` and
   `build.ps1`. The overlay's CMake file registers `native/Cheats.cpp`.
3. Use Visual Studio 2022 or 2026 with Desktop development with C++, the Windows
   SDK, and CMake. Put your European DS ROM (`YV5P`) in
   `ROMandOBBfileHere`. The optional Android OBB enables HD audio.
4. Run `build.bat` and launch the resulting `dist\DragonQuestV.exe`. The first
   build uses the upstream dependency downloads. The build runs in Win32 on
   64-bit Windows.

The addon contains source, build configuration, and tests. Supply game data
through the upstream build. If you want to continue an existing adventure, copy
your `dist\saves` folder into the new build's `dist` folder and keep a backup.

## Combining addons

Install Debug first, including its CMake file. Then install **one** of the following before building.

- [Expanded Wagon](https://github.com/OMGitsMatt45/DQV-Recompiled-Expanded-Wagon) lets you travel with 12 regular party members and keeps the original marriage choices.
- [Polyamory](https://github.com/OMGitsMatt45/DQV-Recompiled-Polyamory) adds multiple marriage routes and includes Expanded Wagon.

## Use

Open **Misc > Settings** in an adventure. From the Game page, press **Q** or
**LB** once to open **Cheats**. Q/W or LB/RB changes pages, Left/Right adjusts
values, and Z/Space or gamepad A confirms actions.

- Battle invincibility and no random battles.
- Separate EXP and gold multipliers from 1× to 64×.
- Max gold, bank balance, casino tokens, and mini medals.
- Heal or revive the party, and add an item by name and quantity.

The adventure-log Settings screen also offers the toggles, multipliers, and
Reset Cheats. Both switches start off and the multipliers start at 1×. Reset
restores those defaults. Money, items, and party recovery become part of the
adventure when you save normally.

The cheats use native gameplay routines. [IV addon](https://github.com/OMGitsMatt45/DQIV-Recompiled-Debug-Addon) ·
[DQV Action Replay reference](https://www.neoseeker.com/dragon-quest-v/action_replay/ds/)

See [validation and play checks](docs/cheats-testing.md).
