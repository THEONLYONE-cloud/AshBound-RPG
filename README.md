# Ashbound — The Last Bellrunner

NEVERMORE · Chapter 1 · Phase 16 release candidate · Windows x64 · C++20 and raylib 6.0

Extract the Windows ZIP and double-click AshBound.exe. From the project folder run releases/AshBound.exe. No installation is required. Choose New Game to see the 28-second opening and play the first fight from the gate. Enter advances a shot. Hold Esc to skip.

The line under each Crawler shows its charge path. During paired fights you have one second to react. A perfect parry lets the first basic sword counter deal double damage before recovery. The Keeper displays its attack number and a bar that fills before release and drains during recovery.

## Reading the HUD

Health and energy appear at the upper left. Each half of the energy meter pays for one Soul Mend. Your equipped weapon appears beside Pause. The bottom row shows unlocked abilities, key bindings and readiness. A check means ready, a gold diamond marks an active effect and a ring shows a recharge or an unmet requirement. Press H to hide the basic control hints.

Pause and open Settings for the controls available on this run. Tab opens the district map with equipment, energy and pickup markers. The map and pause screens suspend timers. Transferring rooms retains energy and cooldowns while clearing temporary effects, including active shielding and stopped time. Death, F7 retry and Continue reset combat resources. Campaign equipment stays saved separately from practice.

## Defense and healing

All three abilities are available from the first fight and in F7 practice.

- Resonance Shield arms automatically after a hit you survive. It blocks the next damaging hit within six seconds. Its 20-second recharge starts when it activates.
- Press Shift on the ground to use Phantom Step. Move left or right to choose a direction. The dodge covers up to 117 pixels in 0.15 seconds, stops at walls and ledges, and recharges in two seconds. Use Q for air dash after collecting the core.
- Press R for Soul Mend. Spend 50 energy to restore up to two missing health points. Successful attacks grant 10 energy once per attack, even when lightning chains. Perfect parries grant 20. Each half of the 100-point meter pays for one heal.

Energy and recharge timers carry between rooms. Death or loading a save resets these combat resources. Pausing suspends them.

## The Chronobell

After defeating the first Brass Crawler, look just left of the Old Courtyard lamp. Press E beside the brass bell to collect it. Press E to close the discovery screen or F to activate immediately. Older saves can return to the Courtyard to collect the bell. F7 practice includes it automatically.

F stops enemies and hazards for five seconds. Move, dodge or attack while the clock is visible. The 30-second recharge starts when you activate the bell. Pause and map screens suspend both timers. A bell sounds when time resumes. Stay clear of suspended attacks. The Keeper remains armored unless its core is exposed, and each opening still permits only one hit.

## Weapon practice

Press F7 at the title for Bellows Keeper practice. Use 1 for the blade or 2 for Thunderfall. J or left click swings the equipped weapon. The hammer takes longer to wind up and recover. Finish the swing or release guard before switching. F7 retries with your current weapon. Practice never changes campaign equipment. In Stage 3 press E at the workshop on the first step of the Service Stairs to equip Thunderfall. If you already cleared both waves there, look beside the left Courtyard exit. The map marks the workshop until collected.

K casts the equipped special. Ember Slash deals two sword hits of damage in one swing and recharges in 6 seconds. Chain Lightning fires a moving bolt from the hammer head toward the nearest enemy ahead within 720 pixels and chains to a second within 440 pixels in the same encounter. It recharges in 12 seconds. Neither special bypasses a closed Keeper seal. Cooldowns are independent and persist across weapon swaps.

To regenerate the hammer art, compile tools/Baker.cs and run it with --hammer from assets/textures.

## Old Courtyard

Walk right until the Brass Crawler locks its feet. Jump over the charge or tap guard just before impact. A timed guard stuns it. Release guard, face the Crawler and strike. Holding guard early blocks the hit. Four basic blade hits defeat each Courtyard Crawler. A second one arrives from the right after the first falls.

Press E at the diamond lamp to heal and set your checkpoint. Defeat returns you to the gate until you light the lamp. Both the lamp and the fight unlock onward travel.

## Route

1. Jump up the floating steps above the lamp. Press E at the upper arch.
2. Jump the stone step and defeat the Gallery Crawler. Move off the striped vent, then strike the Wisp when it sinks and turns blue. Follow the pipe symbol on the map to the Pump Chamber if the gauge is empty. If you fall, the game returns you to the ledge. Go left to the arch and press E to travel back.
3. Walk left off the upper platforms to the floor and pass the lamp. Enter the Service Stairs at the far left with E. Fight two pairs in each of four sections. Each wave saves separately. Step out of striped vents and strike the blue Wisp before it moves.
4. Cross the maintenance gaps and press E inside the blue timing band at each exit. The last valve opens a two-way shortcut between the Courtyard lamp and the Pump Chamber. Walk right from the shortcut. Jump or tap guard as a pressure ripple arrives. Step outside striped vents. After each attack sequence, approach the Keeper from the left and strike the glowing core once. Each broken seal restores health and adds a move to the next sequence. After victory press E beside the core to charge the scarf. Older saves already in the Pump Chamber or carrying the core retain access. Start a new game to play the descent on those saves.
5. Practice jumping onto the low ledge left of the core. Press Q in midair to dash once per landing. Follow the lit pipes left to the lamp shortcut, climb the Courtyard steps and enter the Gallery. Take a running jump from the broken span and dash right near the top.
6. Press E at the lift to board. Watch the seven-bell seal and Mira's message. Select Replay Message or Return to Title with the mouse or arrow keys and Enter. Continue on a completed save places Arkaeon at the lift for replay. F7 practice never writes chapter progress.

The Keeper fight uses an original 48-second looping score embedded in the executable. It quiets during warnings and Chronobell freezes. Combat prioritizes warnings and hits over movement sounds, with up to five simultaneous effects. The game renders up to 1920 × 1080 internally to preserve sprite detail.

Signal.wav contains locally synthesized lift sounds and Microsoft Zira's reading of Mira's closing lines. M toggles audio. Captions stay visible when muted.

## Controls and saves

| Action | Input |
| --- | --- |
| Move, jump | A/D or left/right arrows, hold Space for a full jump |
| Strike, guard | J or left click, S or right click |
| Blade, hammer, special | 1, 2, K |
| Dodge, heal, freeze time | Shift, R, F |
| Interact, air dash | E, Q while airborne |
| Map, letter, zoom, hints | Tab, L, Z, H |
| Pause, mute, boss practice | Esc, M, F7 from title |
| Navigate and select | W/S or up/down, Enter or left click |

Reduced motion and fullscreen are available in Settings.

Continue reads chapter-v4.json under %LOCALAPPDATA%\Ashbound-RPG\NEVERMORE. With no current save, it checks traversal-v3.json and then metroidvania.json. New Game replaces campaign progress after confirmation. After Mira’s recording, Continue returns to the lift landing. The Heart Furnace remains dormant.

## Chapter 1 credits

Arkaeon faces 11 Brass Crawlers, 9 Vent Wisps and the Bellows Keeper. The Keeper score was generated with OpenAI Sound. Combat cues are synthesized in C++. The city, title, Courtyard, Pump Chamber and letter use AI-assisted artwork. The opening adapts the Allegretto rhythm of Beethoven’s Symphony No. 7, Op. 92 from Ernst Pauer’s 1888 piano edition (Augener, plate 8011). Mira’s closing narration uses Microsoft Zira. Windows fonts load from the player's system. The included raylib license covers raylib only.

## Build and test

Open [Ashbound.slnx](Ashbound.slnx) with Visual Studio 2026, Desktop development with C++, MSVC v145 and the Windows SDK. Choose Debug x64 and press F5 to debug or Ctrl+F5 to run. Release x64 produces releases/AshBound.exe. The Debug executable and symbols live in build/Debug/.

The project uses the included raylib 6.0 x64 static library and headers. Paths are relative to the repository. The executable embeds its assets through art.rc. From the repository root, build.cmd builds Release and build.cmd Debug builds Debug.

Run check.cmd for navigation, combat, traversal and checkpoint checks. The optional tools/Baker.cs writes Master.png in its working directory. Run tools/score.py from assets/audio/ if regenerating Stillness.wav. Master.png is ready to use.

See dependencies/raylib/Raylib-license.txt for the raylib license.

No player telemetry is sent.
