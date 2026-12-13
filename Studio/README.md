# Godiva’s Hymn • 2026 New Year cut

The film and matching cover are one directory up. The performance runs 3 minutes and 29 seconds. Load `Lyrics.en.srt` as an optional English subtitle track or upload it separately with the video.

The sibling folder `Original cut` preserves the first movie, cover and complete original Studio folder, including the recording. Its `SHA256SUMS` lets you check the backup with `shasum -a 256 -c SHA256SUMS` from that folder. You can rebuild either version from its own Studio directory.

## Rebuild the film

Keep [StageKit](../StageKit/README.md) and [Godiva](../Godiva/README.md) alongside Studio. The project uses Xcode Command Line Tools, Metal, Core Text and FFmpeg with libx264. Run these commands from the Studio directory. Both movie and cover exports refuse to overwrite an existing output.

```sh
./compile
./movie ../another-cut.mp4
./thumbnail ../another-cover.jpg
python3 verify.py ../another-cut.mp4
```

The renderer builds the scene for each exposure, sends the finished frames straight to the encoder and keeps a small number of frames in memory. The movie script outputs 1920 × 1080 at 60 fps with stereo AAC. Three temporal samples per frame smooth fast action. Choose `SHUTTER=1` for faster tests. The verification script uses NumPy, FFmpeg and FFprobe to decode the video and check the timestamps, frame changes and sync at eight points against `../Godiva/Song.mp3`.

The supplied MP3 and its timing data are in `../Godiva`. The cameras and performance cues are timed specifically for this recording. Regenerating `../Godiva/rhythm.bin` with `python3 rhythm.py` requires NumPy and FFmpeg.

## Preview a change

Run `./compile` after changing the C++ code or shaders. It rebuilds the shared library as needed, including the embedded Metal source. The following commands make a single frame at 156.98 seconds, a contact sheet and a seven-second clip starting at the campus showdown.

```sh
./compile
./still show 156.98 960
W=480 D=3 ./board selects 23.88 46.78 54.19 74.2 79.71 105.7 153.1 156.98 158.36
SHUTTER=1 ./movie ../rehearsal.mp4 151.32 420
```

## Scene guide

| Files | What they control |
| --- | --- |
| `show.h` | Opening skyline, title, stage debut, both choruses, cameras and edit times |
| [band.h](../Godiva/band.h), [basilisk.h](../Godiva/basilisk.h) | Performers, arm articulation, instruments and dragon choreography |
| `drinks.h` | Hydraulic press, wrecking ball and overhead rum barrels |
| `satire.h`, `cognition.h` | Pundits, thinking chip, Grandma and the claw, finger counter, brush and code, preacher, VC and Ryerson |
| `sound.h` | Sound engineer, mixing console, turn and LED displays |
| `encore.h`, `rivalry.h`, `stands.h` | Flying TVs, fiddle duel, skyline flyby, campus, TMU, countdown, SKULE toast and final front row |
| `coda.h` | Songbook, graduation, server failure, fireworks and curtain call |
| `campus.h`, [house.h](../Godiva/house.h), `cabaret.h` | U of T, Toronto skyline, concert and miniature sets, opening and New Year marquees |
| `cover.h` | A separate pose for the cover |
| [StageKit](../StageKit/README.md), `main.mm` | Geometry, materials, font atlas, Metal passes, lens effects, shadows and reflections |
| [Godiva](../Godiva/README.md) insignia files | Placement, colour layers and vector outlines of the insignia |

The C++ scene code animates articulated 3D parts. Faces follow manually timed singing cues, beat position and an amplitude estimate from the full mix. The lip movements are stylized. StageKit issues draw and compute passes directly through Metal. The film uses its offline renderer and has no dependency on the game project.

See [Godiva](../Godiva/README.md) for the shared typography, licenses and insignia sources.
