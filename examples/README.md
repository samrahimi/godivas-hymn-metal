# StageKit examples

[Documentation](https://samrahimi.github.io/godivas-hymn-metal/) · [Library guide](../StageKit/README.md) · [Repository overview](../README.md)

The same mechanical dragon stars in two music videos and a game. The original film keeps the first renderer intact. The New Year cut and the game share one [Metal pipeline](../StageKit/src/Pipeline.mm) and a collection of [C++ models and music](shared/README.md). You can build either independently of the other.

| Project | Start here | What drives the action |
| --- | --- | --- |
| [Godiva’s Hymn · Original cut](godiva-original/README.md) | [Download the film](https://github.com/samrahimi/godivas-hymn-metal/releases/download/v1.0.0/Godivas-Hymn-Original-1080p60.mp4) | The archived renderer evaluates the original performance at a given time in the song. |
| [Godiva’s Hymn · New Year cut](godiva-new-year/README.md) | [Download the film](https://github.com/samrahimi/godivas-hymn-metal/releases/download/v2.0.0/Godivas-Hymn-New-Year-1080p60.mp4) | StageKit samples the revised choreography and streams frames to FFmpeg. |
| [Basilisk Breakdown](basilisk-breakdown/README.md) | [Build and play](basilisk-breakdown/README.md#build-and-play) | Keyboard and mouse input drive a 120 Hz simulation on a Toronto rooftop. |
| [Parcel Drop](parcel-drop/README.md) | [Preview and edit the shot](parcel-drop/README.md#change-the-handoff) | A keyframed arm lifts a printed OBJ crate. Jolt simulates the bounce. |
| [Bellworks](marble-run/README.md) | [Watch the run](https://samrahimi.github.io/godivas-hymn-metal/#bellworks) · [Drop a marble](marble-run/README.md#play) | Orbit a tabletop chain reaction or follow the marble through a loop, lift and spiral. |

## Try a change

- **Change both live projects.** Edit the dragon’s material colours in [shared/basilisk.h](shared/basilisk.h), then rebuild the New Year film and the game. The archive stays unchanged.
- **Change just the film.** Edit a camera move in the [New Year timeline](godiva-new-year/Studio/show.h) and render a still.
- **Change just the game.** Adjust the musicians’ stats in [Level.h](basilisk-breakdown/Level.h) and run the [battle checks](basilisk-breakdown/test).
- **Move the camera closer.** In [Controls.h](marble-run/Controls.h), change `desiredDistance = 14.25` in `Orbit::toggle()` to `desiredDistance = 10`. [Rebuild Bellworks](marble-run/README.md#play) and press **F** to try the new view.

For a small project with no concert assets, start with [Orbit](../StageKit/starters/Orbit.cpp), a six-second sculpture animation, or [Relay](../StageKit/starters/Relay.cpp), a playable marble course. [StageKit’s build guide](../StageKit/README.md) shows how to compile both on a Metal-capable Mac.

## How the refactor was checked

When the renderer moved into StageKit, ten film frames, the cover and 17 game screens matched the previous renders byte for byte on the development Mac. The gameplay highlights MP4 also retained its SHA-256 checksum. A 190-frame live window test ran at about 56 fps on that Mac. Timing, fonts and encoded output can vary across systems.

Run the [engine](../StageKit/test), [battle](basilisk-breakdown/test) and [marble run](marble-run/test) checks from the repository root.

```sh
./StageKit/test --window
./examples/basilisk-breakdown/test
./examples/marble-run/test
```

## Credits

[@samrahimi](https://github.com/samrahimi) directed the project and supplied the recording by sociopathichamster ft. Roko & The Basilisk. OpenAI Codex wrote the animation, renderer and game code. The visuals use procedural geometry and Apple Metal, without Blender, third-party game engines or generative image and video tools. See the [font licenses and insignia sources](shared/README.md#lettering-and-insignia).

The recording contains explicit lyrics. The films and game include flashing lights.
