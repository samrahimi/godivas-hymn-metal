# Godiva’s Hymn · 2026

**The Engineer’s Drinking Song** · sociopathichamster ft. Roko & The Basilisk

[**Download the New Year cut**](https://github.com/samrahimi/godivas-hymn-metal/releases/download/v2.0.0/Godivas-Hymn-New-Year-1080p60.mp4) · [Original cut](https://github.com/samrahimi/godivas-hymn-metal/releases/download/v1.0.0/Godivas-Hymn-Original-1080p60.mp4) · [Lyrics](Studio/Lyrics.en.srt) · [Cover](Godiva%27s%20Hymn%20-%20Cover.jpg)

[![The robot band plays on a Toronto rooftop beneath a mechanical basilisk, fireworks and sweeping spotlights.](docs/film-11286.png)](https://github.com/samrahimi/godivas-hymn-metal/releases/tag/v2.0.0)

*Frame 11,286 of the New Year cut. Toronto, 3 minutes and 8.1 seconds into the song.*

A robot band takes on Toronto, the evening news and forty beers. This is a 3D music video for a 2026 rewrite of the University of Toronto engineering drinking song. Both cuts run **3:29 at 1920 × 1080 and 60 fps**.

[@samrahimi](https://github.com/samrahimi) directed the project and supplied the recording. OpenAI Codex wrote the renderer and the animation code. The performers, instruments, sets and effects are built in C++ and drawn directly through Apple Metal. The original film was built directly on Metal without Blender, a third-party game engine or generative image and video tools.

## Build something new

[**StageKit**](StageKit/README.md) is the reusable C++17 and Metal library shared by the film and [Basilisk Breakdown](Game/README.md), a playable rooftop boss fight. Start with the [mechanical sculpture](StageKit/examples/Orbit.cpp) or the [marble game](StageKit/examples/Relay.cpp). The library and both starters can be copied together into a separate project.

| Folder | Responsibility |
| --- | --- |
| [StageKit](StageKit) | Metal rendering, offline export, native window, input, simulation, audio and tests |
| [Godiva](Godiva/README.md) | Shared musicians, dragon, skyline, insignia, music and typefaces |
| [Studio](Studio/README.md) | Film editing, sets, choreography, cover and encoding |
| [Game](Game/README.md) | Playable encounter, characters, controls, HUD, effects and replays |

The film and game each depend on StageKit and Godiva. Each can be built without the other. The original cut remains a separate archival snapshot.

## Rebuild the shot above

On a Mac with Metal, Xcode Command Line Tools and FFmpeg with libx264, run these commands. The full movies live in [Releases](https://github.com/samrahimi/godivas-hymn-metal/releases) so this experiment only needs the source checkout.

```sh
git clone https://github.com/samrahimi/godivas-hymn-metal.git
cd godivas-hymn-metal
./reproduce-frame
open frame-11286.png
```

The [script](reproduce-frame) compiles the renderer, evaluates the scene at 188.1 seconds and writes a new PNG. Only after rendering does FFmpeg open the reference frame, extracted from the released MP4. It reports structural similarity (SSIM) in the movie’s BT.709 colour space. A score of 1 would be an exact match. Video compression, font versions and hardware can cause differences.

**Try removing the basilisk.** Comment out `basilisk(2,f);` in [the finale](Studio/coda.h#L201) and run `./reproduce-frame band-only.png`. The musicians keep playing. The skyline and stage behind the dragon come into view.

## From beat to pixel

| Start here | What to look for |
| --- | --- |
| [Beat map](Studio/rhythm.py) and [edit timeline](Studio/show.h#L203) | Audio envelopes drive movement. Time in the recording selects the shot and camera. |
| [Mesh construction](StageKit/src/Mesh.h) and [scene primitives](StageKit/Scene.h) | Rounded boxes, spheres, cylinders and rings become thousands of articulated parts. |
| [Guitarist](Godiva/band.h#L548) and [basilisk](Godiva/basilisk.h) | The strumming arm follows the instrument. Segments of the dragon pose along a moving spine. |
| [The foundry](Studio/drinks.h), [news desk](Studio/satire.h) and [campus rivalry](Studio/rivalry.h) | A hydraulic press, a wrecking ball, a pension heist and two clockwork pups. |
| [Metal command encoding](StageKit/src/Pipeline.mm) and [shaders](StageKit/film.metal) | Instanced drawing, shadow maps, reflections, ambient occlusion, stage lighting and bloom. |
| [Movie export](Studio/movie) | Three time samples per frame. Raw frames stream straight to FFmpeg for H.264 video and stereo AAC. |

## Render the full film

Start with an unmodified checkout. The audio, computed beat map, bundled fonts and insignia are included. [Shared content notes](Godiva/README.md) cover the fonts and artwork. [Studio notes](Studio/README.md) describe the preview commands and scene files.

```sh
cd Studio
./compile
./movie ../my-cut.mp4
```

To check timing and audio sync, run `python3 verify.py ../my-cut.mp4` from the same directory with NumPy and FFprobe available. The film contains explicit lyrics and flashing concert lights.

## Two cuts, two snapshots

- **[New Year cut](https://github.com/samrahimi/godivas-hymn-metal/releases/tag/v2.0.0)** · [Studio](Studio) adds the thinking chip, SKULE crowd, sound engineer, TMU pup and New Year finale.
- **[Original cut](https://github.com/samrahimi/godivas-hymn-metal/releases/tag/v1.0.0)** · [Original Studio](Original%20cut/Studio) preserves the first film. The archive includes a regular copy of the MP3 even though its original notes describe a symlink.

Each release includes the film, cover, English subtitles and SHA-256 checksums. For the [original local checksum list](Original%20cut/SHA256SUMS), place the downloaded first film in `Original cut` under the name `Godiva's Hymn (2026).mp4`. The tags record the two completed versions. [Compare their source code](https://github.com/samrahimi/godivas-hymn-metal/compare/v1.0.0...v2.0.0).
