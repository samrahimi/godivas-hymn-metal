# Godiva shared content

The film and the game share this collection of C++ models, graphics and audio. Both link [StageKit](../StageKit/README.md). StageKit itself is independent of this folder.

- [band.h](band.h) contains the musicians, rig helpers, guitar, fiddle and percussion.
- [basilisk.h](basilisk.h) contains the articulated mechanical dragon.
- [house.h](house.h) contains the skyline, concert stage, lights and effects.
- [identity.h](identity.h), [marks.h](marks.h) and [markpaths.h](markpaths.h) define the decal layers and vector paths.
- [Content.h](Content.h) loads the rhythm data and configures the typefaces and decal atlas. The recording is credited to sociopathichamster ft. Roko & The Basilisk.

## Reuse a model

Include the desired header and `<Godiva/Content.h>`. Call `Godiva::load(pathToGodiva)` before starting the renderer. Pass `Godiva::atlas()` to `runWindow` or `renderCLI`. Inside the drawing callback call `Godiva::begin(seconds)` first, then set the camera and build the scene. It resets the scene and samples `rhythm.bin` for the current beat, kick, snare, energy and voice. [Studio/main.mm](../Studio/main.mm) shows the offline setup.

`Studio/rhythm.py` regenerates the five-channel 200 Hz beat map from `Song.mp3`. The script contains timing landmarks specific to this recording. The game build copies the audio, beat map and Fonts directory into its app bundle.

## Lettering and insignia

The renderer uses the Mac’s Avenir Next Bold, Avenir Next Condensed Bold and Iowan Old Style Bold. Four additional typefaces load directly from `Fonts`. The [Google Fonts repository](https://github.com/google/fonts/tree/main/ofl) supplied [Cinzel Decorative](https://github.com/google/fonts/tree/main/ofl/cinzeldecorative), [Graduate](https://github.com/google/fonts/tree/main/ofl/graduate), [JetBrains Mono](https://github.com/google/fonts/tree/main/ofl/jetbrainsmono) and [UnifrakturMaguntia](https://github.com/google/fonts/tree/main/ofl/unifrakturmaguntia). Each license is beside its font file.

The student gear adapts the [Engineering Society’s SKULE artwork](https://skule.ca/assets/skule-logo-white.svg) with gold lettering and a red leaf. See [U of T Engineering](https://undergrad.engineering.utoronto.ca/skule-life/engineering-society/). The T with the maple leaf follows the [Toronto Varsity Blues identity](https://varsityblues.ca/sports/2008/10/8/GEN_1008084651.aspx) using [its vector artwork](https://upload.wikimedia.org/wikipedia/en/0/01/Varsity_Blues_Logo.svg). The emblems use adjusted colours and edges for visibility under stage lighting. All paths used to render them are stored in the source.
