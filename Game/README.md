# Basilisk Breakdown

A single-player 3D arcade boss fight on a Toronto rooftop. The band, mechanical dragon, skyline, and song come from the New Year cut of *Godiva’s Hymn*. A fixed-step simulation now directs the performance. You can play the installed Mac app offline.

## Play

Open **Basilisk Breakdown.app**. Choose a musician, select Standard or the tougher Encore difficulty, and press Return. Destroy all three phases of the Basilisk before your HP runs out. The song has explicit lyrics and the show includes flashing lights.

| Input | Action |
| --- | --- |
| Left / right or 1–3 on the title screen | Choose Codex, Roko or Crash |
| Up / down on the title screen | Change difficulty |
| WASD or arrow keys | Move around the stage |
| Hold J, F or the left mouse button | Attack with automatic targeting |
| Space | Dash in the direction of movement. With no movement input you dash sideways. |
| Q / E, 1–6, mouse wheel or item icons | Change equipment |
| K or right click | Activate a full Overdrive bar |
| H / G | View controls or gear guide. The simulation pauses. |
| M | Toggle sound |
| Escape or P | Pause or resume |
| R / Tab while paused or after the fight | Retry or return to character selection |
| Control–Command–F | Toggle full screen |

Codex deals 15% more damage. Roko moves faster and recovers her dash quickly. Crash has 135 HP and starts with the wrench.

Red marks show where attacks will land. Leave the marked lanes and circles, or dash through waves. A well-timed dash earns charge. Green crosses recover HP. Lightning pickups cool gear and charge Overdrive. Fill the gold stagger meter under the boss’s health to earn a short damage bonus. When Overdrive is ready, press K to clear hazards, cool the entire kit and launch a 40-beer salute. Your best successful time for each difficulty stays on this Mac.

| Slot | Item | Effect |
| --- | --- | --- |
| 1 | Torque Wrench | Throws a spinning wrench for heavy stagger damage |
| 2 | 3D Printer | Every ten blocks that hit print a temporary one-hit shield |
| 3 | Power Chord | A three-note guitar attack charges Overdrive quickly |
| 4 | Volt Violin | Lightning can cancel a nearby incoming fireball |
| 5 | Rubber Duck | A homing flock restores one HP when its lead duck connects |
| 6 | Keg Stand | A foam burst cools the other five items |

## Build and test on macOS

Keep `Game` beside [StageKit](../StageKit/README.md) and [Godiva](../Godiva/README.md). The build uses Xcode Command Line Tools and the macOS frameworks. Run from this folder on a Mac with Metal.

```sh
./build
./test
open "Basilisk Breakdown.app"
```

The build compiles the native app, renders the portraits and icon with Metal, embeds the Metal source in the executable, bundles the music and fonts, and applies an ad hoc local signature. The resulting app can move outside the source folder. It is built for the host Mac architecture and has no Apple notarization.

`./test` exercises movement, timing, collision detection, character abilities, all 18 character and gear combinations, both difficulty settings and the end states without opening a window. Scripted outcomes are regression checks, not predictions of player performance.

```sh
"Basilisk Breakdown.app/Contents/MacOS/Basilisk" --smoke
./replay another-preview.mp4
```

The silent smoke test opens a 190-frame live Metal window, exercises control actions and screen transitions, and exits. The optional replay requires FFmpeg with libx264. It drives a complete Standard run with scripted input, renders every frame at 30 fps, then saves highlights with the effects from the run and an excerpt of the recording. It uses no movie footage as input.

## Engine map

| Files | Responsibility |
| --- | --- |
| [StageKit/Game.h](../StageKit/Game.h) | Input state, 120 Hz simulation clock, floor bounds, collision helpers, deterministic random values and particles |
| [StageKit/Renderer.mm](../StageKit/Renderer.mm), [Pipeline.mm](../StageKit/src/Pipeline.mm) | Shared Metal renderer and real-time presentation. Three in-flight frame buffers, instanced geometry, shadows, reflections, lighting, bloom, edge smoothing and HUD compositing |
| [StageKit/Window.mm](../StageKit/Window.mm) | Native MetalKit window, event dispatch, fixed-step loop and focus handling |
| `App.mm` | Control bindings, pause and retry behaviour, audio routing and best times |
| `Level.h` | Player stats, attacks, heat, pickups, collision rules, boss phase timelines and victory conditions |
| `Scene.h`, `Dragon.h`, `Fighters.h` | Arena, cameras, telegraphs, animated enemy, musician poses and projectiles |
| `Interface.h`, `Bake.h` | Core Graphics and Core Text interface, hit testing and Metal-rendered portraits |
| [StageKit/Audio.h](../StageKit/Audio.h), `Sound.h` | Music playback and mixing in StageKit, 19 game-specific synthesized cues in Sound.h |
| `Playtest.h`, `check.cpp`, `Replay.mm` | Reproducible input sequences, simulation tests and replay rendering |

To tune the fight, start with the `heroes` and `kit` tables and the attack sequence in `World::warn`. To build another encounter, keep the renderer, clock and inputs, then supply a new world update and scene. The example separates `World::tick` from `Rooftop::draw` so the same rules work in a live window, a terminal test and an offline replay.

For a new game independent of the concert, start from [Relay](../StageKit/examples/Relay.cpp). For a new encounter with the same cast, use the [shared models](../Godiva/README.md). The recording is credited to sociopathichamster ft. Roko & The Basilisk. Font licenses and insignia sources are in the Godiva folder.
