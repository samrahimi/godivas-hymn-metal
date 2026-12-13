# Godiva’s Hymn · Original cut

**The Engineer’s Drinking Song (2026)** · sociopathichamster ft. Roko & The Basilisk · 3 min 29 s · 1080p60

[Download the MP4](https://github.com/samrahimi/godivas-hymn-metal/releases/download/v1.0.0/Godivas-Hymn-Original-1080p60.mp4) · [English subtitles](Studio/Lyrics.en.srt) · [Release and checksums](https://github.com/samrahimi/godivas-hymn-metal/releases/tag/v1.0.0) · [New Year cut](../godiva-new-year/README.md) · [StageKit docs](https://samrahimi.github.io/godivas-hymn-metal/)

[![Cover for the original 2026 recording of Godiva’s Hymn](Godiva%27s%20Hymn%20-%20Cover.jpg)](https://github.com/samrahimi/godivas-hymn-metal/releases/tag/v1.0.0)

This is the first version of the University of Toronto engineering drinking song video. Its [Studio](Studio) directory preserves the complete original C++17 scene code, Metal shaders and recording. The historical [production notes](Studio/README.md) mention a symbolic link. This checkout includes a regular copy of `Studio/Song.mp3`, so the film builds independently of the artist’s Downloads folder, the newer StageKit library and the other examples.

## Render a still or the full film

On a Metal-capable Mac with Xcode Command Line Tools and FFmpeg with libx264, start at the repository root.

```sh
cd examples/godiva-original/Studio
./compile
./still show 16.4 960
```

The still appears as `show_16.4.png`. To export the full performance from the same directory, choose a fresh filename.

```sh
./movie ../original-rebuild.mp4
```

The [movie script](Studio/movie) streams frames directly to FFmpeg at 1920 × 1080 and 60 fps with stereo AAC. It samples three instants per frame by default. Set `SHUTTER=1` for quicker previews. The [scene guide](Studio/README.md#scene-guide) identifies the original [camera timeline](Studio/show.h), [character models](Studio/band.h) and [Metal renderer](Studio/main.mm).

## Verify the archive

The [local manifest](SHA256SUMS) covers the original MP4, cover and Studio files. GitHub hosts the film separately as a release asset. From `examples/godiva-original/`, check just the files supplied in the source checkout with this command.

```sh
grep -v '\.mp4$' SHA256SUMS | shasum -a 256 -c -
```

For a complete check, save the downloaded release here as `Godiva's Hymn (2026).mp4` and run `shasum -a 256 -c SHA256SUMS`. A freshly encoded copy may differ at the byte level. Use [verify.py](Studio/verify.py) from the Studio directory with NumPy and FFprobe to check frame timing and audio sync on your own encode.

The [New Year cut](../godiva-new-year/README.md) is the place to try the current shared renderer. You can also [compare the two release snapshots](https://github.com/samrahimi/godivas-hymn-metal/compare/v1.0.0...v2.0.0).
