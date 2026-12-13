# Godiva’s Hymn · New Year cut

**The Engineer’s Drinking Song (2026)** · sociopathichamster ft. Roko & The Basilisk · 3 min 29 s · 1080p60

[Download the MP4](https://github.com/samrahimi/godivas-hymn-metal/releases/download/v2.0.0/Godivas-Hymn-New-Year-1080p60.mp4) · [English subtitles](Studio/Lyrics.en.srt) · [Cover](Godiva%27s%20Hymn%20-%20Cover.jpg) · [Release and checksums](https://github.com/samrahimi/godivas-hymn-metal/releases/tag/v2.0.0) · [StageKit docs](https://samrahimi.github.io/godivas-hymn-metal/)

[![The robot band, mechanical basilisk and fireworks over Toronto in frame 11,286](film-11286.png)](film-11286.png)

A silicon chip learns to think, a TMU pup takes over from Ryerson and the SKULE crowd raises a glass to 2027. This cut expands the [original performance](../godiva-original/README.md). The current source uses the same Metal renderer and [shared models](../shared/README.md) as [Basilisk Breakdown](../basilisk-breakdown/README.md).

## Rebuild this frame

On a Metal-capable Mac with Xcode Command Line Tools and FFmpeg with libx264, run the following from the repository root. The source checkout contains everything needed for this test.

```sh
./reproduce-frame
open frame-11286.png
```

The [script](../../reproduce-frame) rebuilds the scene at 188.1 seconds, then compares it with the [reference frame](film-11286.png) decoded from the published film. Its structural similarity score (SSIM) reaches 1 for an exact match. Encoding, font versions and hardware can affect the result.

**Try an edit.** Comment out `basilisk(2,f);` in [coda.h](Studio/coda.h#L201), then run `./reproduce-frame band-only.png`. The band, skyline and fireworks remain in place. Restore the line to bring the dragon back.

## Render the film

From the repository root, use a fresh output filename.

```sh
cd examples/godiva-new-year/Studio
./compile
./movie ../new-year-rebuild.mp4
```

[Studio’s production guide](Studio/README.md) covers previews, full-film verification and the files behind each scene. [StageKit’s offline host](../../StageKit/Offline.h) takes a time in seconds and calls the [film’s drawing code](Studio/main.mm). The [timeline](Studio/show.h#L203) chooses the shot, and the [beat map](../shared/rhythm.bin) drives performance cues. The renderer streams pixels to FFmpeg, which adds the recording.

For a standalone version of this workflow, see [Orbit](../../StageKit/starters/Orbit.cpp). The film and game use a 16:9 camera and build one scene at a time. A project using StageKit can supply its own models, timing and audio.
