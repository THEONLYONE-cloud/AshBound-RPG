# Mini RPG: Legends Edition

A single-player, 2D action RPG built with **C++20 and raylib 6.0** for Windows x64. Create a hero, explore three dungeons, and fight through waves of enemies in real time. Spend gold in town, claim quest rewards, and save your character between runs.

[Build and run](#build-and-run) · [First adventure](#first-adventure) · [Controls](#controls) · [Classes](#classes) · [Combat](#combat) · [Dungeons](#dungeons) · [Shop](#shop) · [Quests](#quests) · [Saving](#saving) · [Project layout](#project-layout)

## Build and run

### Visual Studio

The tested setup uses **Visual Studio 2026**, the **Desktop development with C++** workload, MSVC **v145**, a Windows SDK, and the **x64** platform. The game opens in a 1280 × 720 window and targets 60 FPS.

1. Install raylib with vcpkg in classic mode if you don't already have it. The project expects the x64 Windows package under `C:\vcpkg\installed\x64-windows` by default.

   ```powershell
   C:\vcpkg\vcpkg.exe install raylib:x64-windows
   ```

2. Open [MiniRPG_Raylib.slnx](MiniRPG_Raylib.slnx). Select **Debug | x64** for development or **Release | x64** for an optimized build.
3. Press **Ctrl+Shift+B** to build. Press **F5** to debug or **Ctrl+F5** to play without the debugger.

### Command line

Open **Developer PowerShell for Visual Studio** in the repository root. Build the solution, then launch from the project directory so the game finds the same assets and save file as a default Visual Studio launch.

```powershell
msbuild .\MiniRPG_Raylib.slnx /p:Configuration=Debug /p:Platform=x64
if ($LASTEXITCODE -ne 0) { throw "Build failed" }
Push-Location .\MiniRPG_Raylib
try {
    & ..\x64\Debug\MiniRPG_Raylib.exe
} finally {
    Pop-Location
}
```

For Release, change both occurrences of `Debug` to `Release`. If vcpkg is installed elsewhere, add an argument such as `"/p:RaylibRoot=D:\vcpkg\installed\x64-windows"` to the MSBuild command. The root should contain `include`, `lib`, `bin`, and `debug`.

The solution builds into `x64\Debug\` or `x64\Release\`. Keep `raylib.dll`, `glfw3.dll`, and the entire `assets\` folder beside the executable when moving a build.

## First adventure

1. Press **1** for New Game. Pick **1** Warrior, **2** Mage, or **3** Archer and press **Enter**.
2. Enter a name of up to 20 letters and spaces. Press **Enter** to customize your hero, then **Enter** again to reach town.
3. Press **1** to explore Greenwood Forest. If a Fate Encounter appears, press **Enter** or **Space** to continue.
4. Move with **A/D**, face the enemy, and tap **Space** to attack. Watch for the enemy's red windup ring. Time a guard just before impact or dash away.
5. Back in town, open **4** to claim eligible quests, then press **6** to save before quitting.

## Controls

You can click menu cards and on-screen buttons. Movement and class specials use the keyboard. **M** toggles audio everywhere except the name entry screen.

### Menus and town

| Screen | Keys | Action |
| --- | --- | --- |
| Main menu | `1` / `2` / `Esc` | New game / load game / quit |
| Class and name | `Enter` / `Esc` | Confirm / go back |
| Customization | `↑` / `↓`, then `←` / `→` | Select a feature, then cycle options |
| Customization | `R` / `H` | Randomize appearance / toggle headgear |
| Town | `1` / `2` / `3` | Explore / shop / stats |
| Town | `4` / `5` / `6` | Quests / dungeon selection / save |
| Town | `C` / `0` or `Esc` | Customize / quit to desktop |
| Dungeon selection | `1` / `2` / `3` | Greenwood Forest / Cursed Crypt / Dragon Peak |
| Shop | `1`–`7` | Buy the corresponding item |
| Shop, stats, quests, dungeon selection | `Esc` | Return to town |
| Encounters, victory, defeat, level-up | `Enter` or `Space` | Advance the screen or finish the reward count |

### Battle

| Action | Keyboard | Mouse |
| --- | --- | --- |
| Move and face left or right | `A` / `D` or `←` / `→` | — |
| Jump | `W` or `↑` | — |
| Dash | `Q` or left `Ctrl` | — |
| Basic attack | `Space`, `J`, or `1` | Left-click inside the arena |
| Guard or parry | Hold `S` or left `Shift` | Hold right-click |
| Class special | `E` | — |
| Use potion | `2` or numpad `2` | Potion button |
| Attempt escape | `3` or numpad `3` | Run Away button |
| Toggle auto-assist | `T` | Auto-Assist button |

## Classes

| Class | HP | ATK | DEF | Trait | Special (`E`) |
| --- | ---: | ---: | ---: | --- | --- |
| Warrior | 70 | 10 | 5 | Highest starting health and defense | **Cleave** lunges forward and hits a wide area |
| Mage | 40 | 16 | 2 | Adds twice the hero's level to strike damage before damage scaling | **Arcane Nova** fires three magic bolts in a fan |
| Archer | 50 | 13 | 2 | Adds 30 percentage points to critical chance and moves faster while unguarded | **Triple Volley** fires three arrows in a fan |

All heroes start at level 1 with two potions, 100 stamina, and no gold. The first level costs 15 XP. Each level grants **+10 max HP, +3 ATK, +2 DEF**, and a full heal. The next XP target is 15 times the new level.

Open customization with **C** in town. Use the class buttons to switch classes and adjust class bonuses. Choose a body preset, skin tone, hair style and color, face, eyes, outfit, cape, and headgear. **Reset Default** restores the current class's appearance. Changes take effect immediately, so **Esc** also keeps them. Use **6** in town to write them to disk.

## Combat

Combat starts in manual mode and continues while you decide what to do. **T** enables automatic basic attacks when an enemy is in range. You still control movement, defense, specials, potions, and escape.

| Mechanic | How it works |
| --- | --- |
| Stamina | Each wave starts with 100. Recover 30 per second between attacks and dashes, or 7.5 per second while guarding. |
| Basic attacks | Spend 16 stamina. Each attack has a windup, an active phase, and recovery. The Warrior attacks at close range. Mages and Archers fire projectiles. |
| Special | Spend 40 stamina with a 2.5-second cooldown. Release guard before using it. |
| Dash | Spend 20 stamina for 0.24 seconds of invulnerability. Cooldown is 0.55 seconds. |
| Guard and parry | Guard within 0.28 seconds before a blockable hit to negate it. A longer guard costs 12 stamina on impact and reduces damage to one quarter, rounded down with a minimum of 1 HP. |
| Combos | Land hits within 2.6 seconds of each other. Each hit after the first adds 5% damage, up to 35%. Taking an unblocked hit breaks the combo. |
| Poison | Lose 3 HP on each of your next three landed hits. A potion clears poison and restores 20–35 HP, capped at max HP. |
| Escape | Each attempt has a 75% chance to return to town. A failed attempt triggers a counterattack. |
| Defeat | Continue to return to town with half your maximum HP and poison cleared. |

## Dungeons

All three dungeons are available at level 1. Select one with **5** in town, then use **1** to explore. A normal run has three waves. The first two enemies come from a level-dependent pool. The last opponent is fixed.

| Dungeon | Waves 1–2 | Added to the pool at level 4 | Wave 3 |
| --- | --- | --- | --- |
| Greenwood Forest | Slime, Goblin | Orc | Troll |
| Cursed Crypt | Skeleton, Zombie | Wraith | Lich |
| Dragon Peak | Fire Imp, Wyvern | Dragon | Demon Lord |

Between waves, recover 18% of max HP rounded down, with a minimum heal of 10 HP up to your maximum. The victory screen totals XP and gold across the run.

**Boss phases.** The Lich, Dragon, and Demon Lord gain 3 ATK when their health falls to 60% or less while still above 30%. At 30% HP or below, an enraged boss gains another 5 ATK and can use a double-damage melee attack that bypasses guard. The Forest's final Troll is a Strong enemy and has no boss phases.

**Fate encounters.** Exploring has a 40% chance to trigger an event. You might find gold, heal at a spring, trip a trap, gain 2 ATK, or face a Shadow Assassin or Golden Mimic. A Golden Mimic ends the run after one fight and awards 300 gold and 5 XP.

## Shop

Press **2** in town. Equipment purchases immediately replace the equipped item in that slot.

| Key | Item | Gold | Effect |
| --- | --- | ---: | --- |
| `1` | Dagger | 20 | +3 ATK, 10% base critical chance |
| `2` | Iron Sword | 60 | +7 ATK, 15% base critical chance |
| `3` | Battle Axe | 100 | +12 ATK, 8% base critical chance |
| `4` | Leather | 30 | +3 DEF |
| `5` | Chain Mail | 70 | +6 DEF |
| `6` | Plate | 130 | +11 DEF |
| `7` | Potion | 15 | Restore 20–35 HP and cure poison when used |

The Dagger has the shortest attack cycle and the Battle Axe the longest. The Archer's speed bonus shortens windup and recovery, subject to the minimum timing limit.

## Quests

| Quest | Objective | Reward | How to claim |
| --- | --- | --- | --- |
| Goblin Slayer | Defeat 3 Goblins | 80 gold and 2 potions | Open Quests in town |
| Rising Hero | Reach level 5 | +4 ATK and +2 DEF | Open Quests in town |
| Dragon Slayer | Defeat a Dragon in Dragon Peak | +15 max HP and a full heal | Automatic |

For **Dragon Slayer**, look for the Dragon in the first two waves from level 4 onward. Defeating the Demon Lord in wave three does not complete this quest.

## Saving

Save manually before quitting. Press **6** in town to overwrite the single `save.txt` slot. Press **2** on the main menu to load it. Progress includes your hero, appearance, equipment, inventory, quest flags, selected dungeon, and parry statistics. Battles do not resume mid-wave.

The game reads `save.txt` and `assets\` relative to its **working directory**. If a save appears missing, check which folder you launched from. A Visual Studio launch normally uses `MiniRPG_Raylib\`, while opening the executable directly can use `x64\Debug\` or `x64\Release\`. Back up your save before replacing it. Local saves and build folders are ignored by Git.

## Project layout

| Path | Contents |
| --- | --- |
| [main.cpp](main.cpp) | Window setup, game loop, frame timing, and shutdown |
| [src/core](src/core/) | Shared game state, input, audio, textures, and timers |
| [src/entities](src/entities/) | Hero, enemy, and shared health logic |
| [src/combat](src/combat/) | Encounters, AI, attack timing, collision, and damage |
| [src/customization](src/customization/) | Class definitions, appearance editor, and equipment visuals |
| [src/screens](src/screens/) | Menus, town, battle, outcomes, and screen transitions |
| [src/renderer](src/renderer/) | Character drawing, particle effects, and frame rendering |
| [src/ui](src/ui/) | Shared buttons, panels, and status bars |
| [src/persistence](src/persistence/) | Save and load logic |
| [MiniRPG_Raylib](MiniRPG_Raylib/) | Visual Studio project, filters, and [game assets](MiniRPG_Raylib/assets/) |

## Troubleshooting

- **Missing raylib header or library.** Select x64 and check that `RaylibRoot` points to the package directory containing `include\raylib.h`, `lib\raylib.lib`, and `debug\lib\raylib.lib`.
- **Missing DLLs, backgrounds, or audio.** Rebuild the solution. Check for both DLLs beside the executable and for `assets\backgrounds` and `assets\audio` under the working directory. Press **M** to check mute status.
- **LNK1101 involving MSPDB140.DLL.** Retry the build from the matching Visual Studio Developer PowerShell or Developer Command Prompt.

## License

See the [MIT license](LICENSE).
