# StageKit

**A C++17 library for 3D animation and native Mac games, built directly on Apple Metal.**

[**Documentation**](https://samrahimi.github.io/godivas-hymn-metal/) · [Quickstart](https://samrahimi.github.io/godivas-hymn-metal/#quickstart) · [Library guide](StageKit/README.md) · [Example projects](examples/README.md) · [15-second reel](https://samrahimi.github.io/godivas-hymn-metal/media/reel.mp4)

[![Codex and the mechanical Basilisk on a Toronto rooftop, rendered in StageKit](docs/media/hero.jpg)](https://samrahimi.github.io/godivas-hymn-metal/)

StageKit grew out of *Godiva’s Hymn*, a 3D music video for a 2026 rewrite of the University of Toronto engineering drinking song. The New Year cut and the playable game *Basilisk Breakdown* use the same renderer, musicians, dragon and skyline. The film poses the dragon at a time in the recording. In the game it tracks the player and reacts to hits.

You can copy [`StageKit/`](StageKit) into a fresh project. It includes two small C++ starters that work without any concert assets. Even the [banner above](examples/shared/banner.cpp) is an editable C++ scene.

## Run your first project

Use a Metal-capable Mac with Xcode Command Line Tools. Run `xcode-select --install` if you need them. For image and movie export, install FFmpeg with libx264.

```sh
git clone https://github.com/samrahimi/godivas-hymn-metal.git
cd godivas-hymn-metal
./StageKit/compile StageKit/starters/Relay.cpp -o relay
./relay
```

In [Relay](StageKit/starters/Relay.cpp), steer the marble through five targets with **WASD** or the **arrow keys**. **Space** resets the course and **Escape** exits. Change a coordinate in `course`, then recompile and play.

> **Bellworks has moved to [samrahimi/bellworks](https://github.com/samrahimi/bellworks).** All future updates to the marble run editor and Mac app will happen there. The [StageKit example](examples/marble-run/) remains here as a snapshot.

[Watch the tabletop marble run](https://samrahimi.github.io/godivas-hymn-metal/#bellworks) or [build the latest Mac app](https://github.com/samrahimi/bellworks#play). Follow the marble through the loop, slow down the jump and see how the last domino rings the bell.

Prefer animation? [Orbit](StageKit/starters/Orbit.cpp) draws a six-second mechanical loop. [Render a still or export the loop](https://samrahimi.github.io/godivas-hymn-metal/#animation) with the same library.

## Edit a running project

Try the [live preview](StageKit/modules/live/README.md). Run one command at a time and press Escape to close the preview.

```sh
./StageKit/live --draw orbit StageKit/starters/Orbit.cpp
./StageKit/live --game Relay StageKit/starters/Relay.cpp
```

Save a change to a colour in either starter. The preview keeps the last good build on screen until the new one renders a frame. Scenes keep their time. For deterministic keyboard games, the new build replays input to the current simulation tick. You can also use `--headless preview.png --time 1.2` to update an image on every successful edit.

The [optional modules](StageKit/modules/README.md) keep extra dependencies out of the default build. Include [animation](StageKit/modules/animation/README.md) for keyframes, clip blending, skeletons, two-bone IK and skinning. Pass `--mesh` for [OBJ and textured triangle meshes](StageKit/modules/mesh/README.md) or `--physics` for [Jolt rigid bodies and joints](StageKit/modules/physics/README.md). The first physics build downloads and verifies Jolt v5.7.0, then caches it locally.

[![A robot lifts a printed crate in Parcel Drop](docs/media/depot.jpg)](examples/parcel-drop/README.md)

Try all four together in [Parcel Drop](examples/parcel-drop/README.md). Change the arm’s path or the impulse on the crate, save, and press Space to play.

```sh
./StageKit/live --mesh --physics --paused --time 2.43 examples/parcel-drop/Depot.cpp
```

## Explore the projects

| Project | What’s inside | Try it |
| --- | --- | --- |
| [Godiva’s Hymn · Original cut](examples/godiva-original/README.md) | The first performance, with its own archived renderer, shaders and recording | [Download v1 MP4](https://github.com/samrahimi/godivas-hymn-metal/releases/download/v1.0.0/Godivas-Hymn-Original-1080p60.mp4) |
| [Godiva’s Hymn · New Year cut](examples/godiva-new-year/README.md) | The thinking chip, SKULE crowd, TMU pup, sound engineer and fireworks finale | [Download v2 MP4](https://github.com/samrahimi/godivas-hymn-metal/releases/download/v2.0.0/Godivas-Hymn-New-Year-1080p60.mp4) |
| [Basilisk Breakdown](examples/basilisk-breakdown/README.md) | A rooftop boss fight with three musicians, six items and two difficulties | [Build and play](examples/basilisk-breakdown/README.md#build-and-play) |
| [Parcel Drop](examples/parcel-drop/README.md) | A five-second robot arm animation using a textured OBJ, inverse kinematics and Jolt | [Edit the handoff](examples/parcel-drop/README.md#change-the-handoff) |
| [Bellworks](https://github.com/samrahimi/bellworks) | An interactive marble run with curved rails, a counterweight lift and synthesized sound | [Watch the run](https://samrahimi.github.io/godivas-hymn-metal/#bellworks) · [Build and play](https://github.com/samrahimi/bellworks#play) |

The films run **3:29 at 1920 × 1080 and 60 fps**. Each [release](https://github.com/samrahimi/godivas-hymn-metal/releases) includes the movie, cover, English subtitles and SHA-256 checksums. [Compare the two release snapshots](https://github.com/samrahimi/godivas-hymn-metal/compare/v1.0.0...v2.0.0) or browse the New Year [lyrics](examples/godiva-new-year/Studio/Lyrics.en.srt) and [cover](examples/godiva-new-year/Godiva%27s%20Hymn%20-%20Cover.jpg). The recording contains explicit lyrics. The films and game include flashing lights.

Build Basilisk Breakdown from the repository root.

```sh
./examples/basilisk-breakdown/build
open "examples/basilisk-breakdown/Basilisk Breakdown.app"
```

## Rebuild a shot from the film

From the repository root, recreate [frame 11,286](examples/godiva-new-year/film-11286.png) of the New Year cut. The source checkout contains everything you need for the scene, including the recording, beat map and fonts.

```sh
./reproduce-frame
open frame-11286.png
```

The [script](reproduce-frame) evaluates the finale at 188.1 seconds, then compares your render with a frame decoded from the released MP4. The structural similarity score (SSIM) reached 0.976500 on the development Mac. A score of 1 means an exact match. Video compression, fonts and hardware can affect the result.

**Try removing the dragon.** Comment out `basilisk(2,f);` in [coda.h](examples/godiva-new-year/Studio/coda.h#L201) and run `./reproduce-frame band-only.png`. The band keeps playing and you can see the skyline behind the dragon. Restore the line before you [render the full film](examples/godiva-new-year/Studio/README.md#export-and-verify).

## How the code fits together

The New Year film and the game each depend on [StageKit](StageKit/README.md) and [examples/shared](examples/shared/README.md). You can build either independently. The original cut stays self-contained so you can [verify the archive](examples/godiva-original/README.md#verify-the-archive).

| Change | Start here |
| --- | --- |
| Animate a shot | The [beat map](examples/godiva-new-year/Studio/rhythm.py) drives movement. The [timeline](examples/godiva-new-year/Studio/show.h#L203) selects the camera and scene. [Offline.h](StageKit/Offline.h) supports rendering any timestamp. |
| Change gameplay | [Level.h](examples/basilisk-breakdown/Level.h) advances the battle at 120 Hz. [Scene.h](examples/basilisk-breakdown/Scene.h) draws the current state. The window, tests and replay use the same rules. |
| Reshape the marble run | [Run.h](examples/marble-run/Run.h) defines the curves the marble follows. [Machine.h](examples/marble-run/Machine.h) uses the same curves to build the rails with the [mesh module](StageKit/modules/mesh/README.md). |
| Reuse a performer | The [musicians](examples/shared/band.h) and [Basilisk](examples/shared/basilisk.h) are articulated C++ models. [Draw one in a new scene](examples/shared/README.md#render-a-musician-from-c). |
| Design a surface | [Scene.h](StageKit/Scene.h) defines shapes, transforms, lights and materials. Most detail comes from geometry and surface properties. [A texture atlas](StageKit/src/FontAtlas.h) supplies lettering and insignia. [Compare four materials](https://samrahimi.github.io/godivas-hymn-metal/#scene). |
| Change lighting in both projects | [Pipeline.mm](StageKit/src/Pipeline.mm) batches geometry and encodes the Metal passes. [film.metal](StageKit/film.metal) computes lighting, shadows, reflections, ambient occlusion and bloom. |

Write scenes and game logic in C++17. StageKit uses Objective-C++ to connect that code to Apple’s window, graphics and audio frameworks. Metal Shading Language runs on the GPU. Both live and offline rendering use a 16:9 camera and one active scene at a time.

## Check your changes

```sh
./StageKit/test --window
./examples/basilisk-breakdown/test
./examples/marble-run/test
```

When the renderer moved into StageKit, ten uncompressed film frames, the cover and 17 game screens matched the previous renders byte for byte. The gameplay highlights MP4 kept its SHA-256 checksum. A 190-frame live test ran at about 56 fps on the development Mac. The [testing guide](https://samrahimi.github.io/godivas-hymn-metal/#testing) covers CPU-only checks, GPU output, the native window, replays and film comparisons.

## Documentation and credits

GitHub Pages serves the [documentation](https://samrahimi.github.io/godivas-hymn-metal/) from [`/docs`](docs) on `main`. Edit the static HTML, CSS and JavaScript directly. To preview locally, run `python3 -m http.server 8000 --directory docs --bind 127.0.0.1` from the repository root and open [localhost:8000](http://localhost:8000/).

[@samrahimi](https://github.com/samrahimi) directed the project and supplied the recording of *Godiva’s Hymn · The Engineer’s Drinking Song* by sociopathichamster ft. Roko & The Basilisk. OpenAI Codex wrote the renderer, animation and game code. The visuals were built without Blender, third-party game engines or generative image and video tools. See the [font licenses and insignia sources](examples/shared/README.md#lettering-and-insignia).
