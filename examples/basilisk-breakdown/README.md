# Basilisk Breakdown

[StageKit docs](https://samrahimi.github.io/godivas-hymn-metal/) · [All examples](../README.md) · [New Year film](../godiva-new-year/README.md) · [Shared cast](../shared/README.md)

Pick one of three robot musicians and bring down the mechanical Basilisk in a single-player rooftop battle. The same C++ functions draw the band, dragon and Toronto skyline in the game and the New Year cut of *Godiva’s Hymn*. Here the dragon follows the player and reacts to hits, while the music still drives its running lights.

[![A rooftop boss fight in Basilisk Breakdown](../../docs/media/arena.jpg)](https://samrahimi.github.io/godivas-hymn-metal/#basilisk)

## Build and play

Start at the repository root on a Metal-capable Mac with Xcode Command Line Tools.

```sh
cd examples/basilisk-breakdown
./build
open "Basilisk Breakdown.app"
```

The [build script](build) links [StageKit](../../StageKit/README.md), embeds the shaders and renders the portraits and app icon. It bundles the soundtrack, beat map and fonts from [examples/shared](../shared/README.md). The film projects are optional. The app runs offline and can move outside the source directory. It is built for the host Mac architecture with an ad hoc signature and has no Apple notarization.

## Controls

Choose a musician, select Standard or the tougher Encore difficulty, and press Return. Destroy all three phases of the Basilisk before your HP runs out. The song has explicit lyrics and the show includes flashing lights.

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

## Test and record

Run these commands from `examples/basilisk-breakdown/` after building the game.

```sh
./test
"Basilisk Breakdown.app/Contents/MacOS/Basilisk" --smoke
./replay another-preview.mp4
```

- [Battle checks](check.cpp) run on the CPU without opening a window. They cover movement, timing, collision detection, abilities, all 18 musician and gear combinations, both difficulties and the end states.
- The silent smoke test opens a live Metal window, exercises simulated input and menu transitions over 190 frames, then closes.
- [Replay](replay) requires FFmpeg with libx264. It simulates a complete Standard run, renders every frame at 30 fps and saves selected highlights at 1280 × 720. The soundtrack combines 19 possible synthesized effects with an excerpt from the recording.

## Change the encounter

Start with the `heroes` and `kit` tables in [Level.h](Level.h). Edit `World::warn` to change the order of the attacks. Run `./test` after adjusting the rules and `./build` to play the new version.

[World::tick](Level.h) advances combat in steps of 1/120 second. [Rooftop::draw](Scene.h) reads the resulting world to build a 3D scene. This separation lets the native window, CPU tests and offline replay run the same rules.

| Source | Responsibility |
| --- | --- |
| [App.mm](App.mm), [Window.mm](../../StageKit/Window.mm) | Game bindings, focus and pause behaviour, best times, native MetalKit window and input dispatch |
| [Game.h](../../StageKit/Game.h) | Fixed-step clock, floor bounds, collision helpers, repeatable random numbers and particles |
| [Fighters.h](Fighters.h), [Dragon.h](Dragon.h) | Movement, hit reactions and poses for the [musicians](../shared/band.h) and [dragon](../shared/basilisk.h) |
| [Scene.h](Scene.h) | Arena, cameras, hazard markers and projectiles |
| [Pipeline.mm](../../StageKit/src/Pipeline.mm), [Renderer.mm](../../StageKit/Renderer.mm) | Shared lighting, reflections and shadows, plus real-time display and HUD compositing |
| [Interface.h](Interface.h), [Bake.h](Bake.h) | Core Graphics and Core Text menus, hit testing and Metal-rendered portraits |
| [Audio.h](../../StageKit/Audio.h), [Sound.h](Sound.h) | Music playback and mixing in StageKit, synthesized effects in the game |
| [Playtest.h](Playtest.h), [Replay.mm](Replay.mm) | Scripted input and offline replay rendering |

For a smaller game with its own artwork, try [Relay](../../StageKit/starters/Relay.cpp). The library supplies the native window, fixed-step loop and renderer. Its current camera is 16:9 and it draws one scene at a time.

Music by sociopathichamster ft. Roko & The Basilisk. See [font licenses and insignia sources](../shared/README.md#lettering-and-insignia).
