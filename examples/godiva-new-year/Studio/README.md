# New Year cut production guide

[Film and downloads](../README.md) · [Scene API](API.txt) · [StageKit docs](https://samrahimi.github.io/godivas-hymn-metal/) · [Original cut](../../godiva-original/README.md)

Work from `examples/godiva-new-year/Studio/` on a Metal-capable Mac with Xcode Command Line Tools and FFmpeg with libx264. Keep the repository layout intact. [StageKit](../../../StageKit/README.md) provides the renderer and [examples/shared](../../shared/README.md) provides the models, typography, music and beat map. The game project is optional.

## Preview an edit

```sh
./compile
./still show 156.98 960
W=480 D=3 ./board selects 23.88 46.78 54.19 74.2 79.71 105.7 153.1 156.98 158.36
SHUTTER=1 ./movie ../rehearsal.mp4 151.32 420
```

These commands write a 960-pixel still, a three-column contact sheet and seven seconds of the campus showdown. The last two arguments to `movie` are the starting time in seconds and the frame count. The still and board scripts replace previews of the same name. The movie and cover scripts require fresh filenames.

Recompile after changing C++ code or shaders. The [compile script](compile) rebuilds the static library as needed and embeds the Metal source. [main.mm](main.mm) loads the shared assets, then asks StageKit to draw the [scene](show.h#L203) at each exposure time. Beat position, vocal energy and hand-timed singing cues drive the articulated performers.

## Export and verify

```sh
./compile
./movie ../another-cut.mp4
./thumbnail ../another-cover.jpg
python3 verify.py ../another-cut.mp4
```

The [offline renderer](../../../StageKit/Offline.mm) samples three instants per frame by default and streams BGRA pixels directly to FFmpeg. The [movie script](movie) adds stereo AAC and encodes H.264 at 1920 × 1080 and 60 fps. Use `SHUTTER=1` for faster previews. The [cover](cover.h) uses a separate pose.

[verify.py](verify.py) requires NumPy, FFmpeg and FFprobe. It checks the complete film’s duration, frame changes, timestamps and audio sync at eight points against [Song.mp3](../../shared/Song.mp3). For a single-frame comparison, run [reproduce-frame](../../../reproduce-frame) from the repository root.

The [beat data](../../shared/rhythm.bin) is already included. Run `python3 rhythm.py` with NumPy and FFmpeg to regenerate it for both the film and the game. The [timing landmarks](rhythm.py), shot changes and lip movements are specific to this recording.

## Scene guide

| Source | What to edit |
| --- | --- |
| [show.h](show.h) | Opening skyline, stage debut, choruses, camera movement and edit times |
| [band.h](../../shared/band.h), [basilisk.h](../../shared/basilisk.h) | Performers, articulated arms, instruments and dragon choreography |
| [drinks.h](drinks.h) | Hydraulic press, wrecking ball and overhead rum barrels |
| [satire.h](satire.h), [cognition.h](cognition.h) | News desk, thinking chip, Grandma and the claw, finger counter, brush and code, preacher and investor |
| [sound.h](sound.h) | Sound engineer, console, turn and LED displays |
| [encore.h](encore.h), [rivalry.h](rivalry.h), [stands.h](stands.h) | Flying TVs, fiddle duel, Ryerson and TMU pups, countdown, SKULE toast and audience |
| [coda.h](coda.h) | Songbook, graduation, server failure, fireworks and curtain call |
| [campus.h](campus.h), [house.h](../../shared/house.h), [cabaret.h](cabaret.h) | U of T, Toronto skyline, concert sets and New Year marquees |
| [Pipeline.mm](../../../StageKit/src/Pipeline.mm), [film.metal](../../../StageKit/film.metal) | Shared lighting, shadows, reflections, bloom and lens effects |

See [shared content credits](../../shared/README.md#lettering-and-insignia) for the typefaces, licenses and insignia sources.
