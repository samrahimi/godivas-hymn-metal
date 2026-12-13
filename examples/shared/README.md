# Shared Godiva models and music

[StageKit docs](https://samrahimi.github.io/godivas-hymn-metal/) · [New Year cut](../godiva-new-year/README.md) · [Basilisk Breakdown](../basilisk-breakdown/README.md)

The film and the game share this cast, concert stage and recording. Changing a costume, instrument or armour plate here affects both projects on their next build. The [original cut](../godiva-original/README.md) preserves its own snapshot. [StageKit](../../StageKit/README.md) and its starters work independently of these files.

| Source | What it provides |
| --- | --- |
| [band.h](band.h) | Robot musicians, articulated hands and arms, helmets, guitar, fiddle and percussion |
| [basilisk.h](basilisk.h) | The dragon’s head, overlapping armour, tail, facial expressions and materials |
| [house.h](house.h) | Toronto skyline, stage, concert lighting, speakers, fireworks and confetti |
| [identity.h](identity.h), [marks.h](marks.h), [markpaths.h](markpaths.h) | Decal placement, colour layers and vector outlines for the insignia |
| [Content.h](Content.h) | Beat data loading, font selection and the decal atlas |

## Render a musician from C++

Save this as `musician.cpp` at the repository root. The call to `band(0)` draws the guitarist. Change the argument to `1` for the fiddler or `2` for the drummer.

```cpp
#include <StageKit/Offline.h>
#include <examples/shared/Content.h>
#include <examples/shared/band.h>

int main(int argc, char **argv) {
    Godiva::load("examples/shared");
    return StageKit::renderCLI(argc, argv, [](float seconds) {
        Godiva::begin(seconds);
        StageKit::camera({0, 2.4, 8}, {0, 2, 0}, 36);
        StageKit::box({0, -.1f, 0}, {32, .2f, 32}, StageKit::M(0x152642, .45, .22));
        band(0);
    }, Godiva::atlas());
}
```

Compile with [StageKit’s helper](../../StageKit/compile) and pipe one frame to FFmpeg. Run both commands from the repository root so the example can find the assets.

```sh
./StageKit/compile musician.cpp -o musician
./musician 960 19.14 1 30 1.5 | ffmpeg -v error -f rawvideo -pixel_format bgra \
  -s 960x540 -i pipe:0 -frames:v 1 -n musician.png
```

`Godiva::begin` clears the scene and samples [rhythm.bin](rhythm.bin) for the current beat, kick, snare, energy and vocal envelope. Call it before positioning the camera or drawing other objects. The offline [Studio host](../godiva-new-year/Studio/main.mm) and the interactive [game](../basilisk-breakdown/App.mm) both pass `Godiva::atlas()` to the renderer.

## Soundtrack and timing

[Song.mp3](Song.mp3) is the recording by sociopathichamster ft. Roko & The Basilisk. The five-channel beat map stores 200 samples per second. Regenerate it with `python3 examples/godiva-new-year/Studio/rhythm.py` from the repository root using NumPy and FFmpeg. The [script](../godiva-new-year/Studio/rhythm.py) contains timing landmarks specific to this recording. Changing the recording also requires retiming the animation cues.

## Lettering and insignia

The renderer uses the Mac’s Avenir Next Bold, Avenir Next Condensed Bold and Iowan Old Style Bold. Four additional typefaces load directly from [Fonts](Fonts). The [Google Fonts repository](https://github.com/google/fonts/tree/main/ofl) supplied [Cinzel Decorative](https://github.com/google/fonts/tree/main/ofl/cinzeldecorative), [Graduate](https://github.com/google/fonts/tree/main/ofl/graduate), [JetBrains Mono](https://github.com/google/fonts/tree/main/ofl/jetbrainsmono) and [UnifrakturMaguntia](https://github.com/google/fonts/tree/main/ofl/unifrakturmaguntia). Read the bundled licenses for [Cinzel Decorative](Fonts/cinzeldecorative-OFL.txt), [Graduate](Fonts/graduate-OFL.txt), [JetBrains Mono](Fonts/jetbrainsmono-OFL.txt) and [UnifrakturMaguntia](Fonts/unifrakturmaguntia-OFL.txt).

The student gear adapts the [Engineering Society’s SKULE artwork](https://skule.ca/assets/skule-logo-white.svg) with gold lettering and a red leaf. See [U of T Engineering](https://undergrad.engineering.utoronto.ca/skule-life/engineering-society/). The T with the maple leaf follows the [Toronto Varsity Blues identity](https://varsityblues.ca/sports/2008/10/8/GEN_1008084651.aspx) using [its vector artwork](https://upload.wikimedia.org/wikipedia/en/0/01/Varsity_Blues_Logo.svg). The emblems use adjusted colours and edges for visibility under stage lighting. All paths used to render them are stored in the source.
