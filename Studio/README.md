# Godiva’s Hymn • 2026 New Year cut

The film and matching cover are one directory up. The performance runs 3 minutes and 29 seconds. Load `Lyrics.en.srt` as an optional English subtitle track or upload it separately with the video.

The sibling folder `Original cut` preserves the first movie, cover and complete original Studio folder, including the recording. Its `SHA256SUMS` lets you check the backup with `shasum -a 256 -c SHA256SUMS` from that folder. You can rebuild either version from its own Studio directory.

## Rebuild the film

On this Mac, the project uses the Xcode command line tools, Metal, Core Text and FFmpeg with libx264. Run these commands from the Studio directory. Both movie and cover exports refuse to overwrite an existing output.

```sh
./compile
./movie ../another-cut.mp4
./thumbnail ../another-cover.jpg
python3 verify.py ../another-cut.mp4
```

The renderer builds the scene for each exposure, sends the finished frames straight to the encoder and keeps a small number of frames in memory. The movie script outputs 1920 × 1080 at 60 fps with stereo AAC. Three temporal samples per frame smooth fast action. Choose `SHUTTER=1` for faster tests. The verification script uses NumPy, FFmpeg and FFprobe to decode the video and check the timestamps, frame changes and sync at eight points against `Song.mp3`.

The supplied MP3 and its timing data are included here. The cameras and performance cues are timed specifically for this recording. Regenerating `rhythm.bin` with `python3 rhythm.py` requires NumPy and FFmpeg.

## Preview a change

Recompile after changing C++ files. The renderer reads the Metal shaders at startup. The following commands make a single frame at 156.98 seconds, a contact sheet and a seven-second clip starting at the campus showdown.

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
| `band.h`, `basilisk.h` | Performers, arm articulation, instruments and dragon choreography |
| `drinks.h` | Hydraulic press, wrecking ball and overhead rum barrels |
| `satire.h`, `cognition.h` | Pundits, thinking chip, Grandma and the claw, finger counter, brush and code, preacher, VC and Ryerson |
| `sound.h` | Sound engineer, mixing console, turn and LED displays |
| `encore.h`, `rivalry.h`, `stands.h` | Flying TVs, fiddle duel, skyline flyby, campus, TMU, countdown, SKULE toast and final front row |
| `coda.h` | Songbook, graduation, server failure, fireworks and curtain call |
| `campus.h`, `house.h`, `cabaret.h` | U of T, Toronto skyline, concert and miniature sets, opening and New Year marquees |
| `cover.h` | A separate pose for the cover |
| `stage.h`, `mesh.h`, `main.mm`, `film.metal` | Geometry, materials, font atlas, Metal passes, lens effects, shadows and reflections |
| `identity.h`, `marks.h`, `markpaths.h` | Placement, colour layers and vector outlines of the insignia |

The C++ scene code animates articulated 3D parts. Faces follow manually timed singing cues, beat position and an amplitude estimate from the full mix. The lip movements are stylized. A small Objective-C++ renderer issues the draw and compute passes directly through Metal. No game engine or generative image or video model is involved.

## Lettering and insignia

The renderer uses the Mac’s Avenir Next Bold, Avenir Next Condensed Bold and Iowan Old Style Bold. Four additional typefaces load directly from `Fonts`. The [Google Fonts repository](https://github.com/google/fonts/tree/main/ofl) supplied [Cinzel Decorative](https://github.com/google/fonts/tree/main/ofl/cinzeldecorative), [Graduate](https://github.com/google/fonts/tree/main/ofl/graduate), [JetBrains Mono](https://github.com/google/fonts/tree/main/ofl/jetbrainsmono) and [UnifrakturMaguntia](https://github.com/google/fonts/tree/main/ofl/unifrakturmaguntia). Each license is beside its font file.

The student gear adapts the [Engineering Society’s SKULE artwork](https://skule.ca/assets/skule-logo-white.svg) with gold lettering and a red leaf. See [U of T Engineering](https://undergrad.engineering.utoronto.ca/skule-life/engineering-society/). The T with the maple leaf follows the [Toronto Varsity Blues identity](https://varsityblues.ca/sports/2008/10/8/GEN_1008084651.aspx) using [its vector artwork](https://upload.wikimedia.org/wikipedia/en/0/01/Varsity_Blues_Logo.svg). The emblems use adjusted colours and edges for visibility under stage lighting. All paths used to render them are stored in the source.
