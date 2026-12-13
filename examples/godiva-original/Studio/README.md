# Godiva’s Hymn • 2026

The full film and matching cover are one directory up. The performance runs for 3 minutes and 29 seconds. `Lyrics.en.srt` contains optional timed English lyrics. Load it as an external subtitle track in your player or upload it separately with the video.

## Rebuild the film

On this Mac, the project uses the Xcode command line tools, Metal, CoreText and FFmpeg with libx264. Run the following from this directory. Existing output files are protected against overwriting.

```sh
./compile
./movie ../another-cut.mp4
```

The renderer builds the scene for each exposure, sends it straight to the encoder, and keeps only a small number of frames in memory. The movie script outputs 1920 × 1080 at 60 fps with stereo AAC. Three temporal samples per frame smooth fast action. Choose `SHUTTER=1` for faster tests.

`Song.mp3` is a symbolic link to the original MP3 in Downloads. If you move the project, put the original audio under that filename in the studio folder or update the link. The included `rhythm.bin` stores the beat map and audio envelopes. Regenerating it with `python3 rhythm.py` requires NumPy and FFmpeg. The cameras and performance cues are timed specifically for this recording.

## Preview a change

Recompile after changing C++ files. The renderer reads the Metal shaders at startup. These commands make a single frame at 16.4 seconds, a contact sheet, a seven-second clip of the finale, and a new cover.

```sh
./compile
./still show 16.4 960
./board selects 3.5 16.4 43.9 67.5 121.8 135.2 151.7 188.1
SHUTTER=1 ./movie ../rehearsal.mp4 186.82 420
./thumbnail ../cover.jpg
```

## Scene guide

| Files | What they control |
| --- | --- |
| `show.h` | Opening skyline, title, stage debut, both choruses, the news and the other critics |
| `encore.h` | Flying TVs, fiddle duel, skyline flyby, campus and clock gag |
| `coda.h` | Songbook, graduation, server failure, fireworks and curtain call |
| `band.h`, `basilisk.h`, `satire.h` | Characters, instruments and animation |
| `campus.h`, `house.h`, `cabaret.h` | Theatrical interpretation of U of T, city, concert and miniature sets |
| `cover.h` | A separate pose for the cover |
| `stage.h`, `mesh.h`, `main.mm`, `film.metal` | Geometry, materials, font atlas, Metal passes, lens effects, shadows and reflections |

The characters use articulated geometric parts. Their faces follow manually timed singing cues, beat position and an amplitude estimate from the full mix. The lip movements are stylized. No image or video synthesis model is involved.
