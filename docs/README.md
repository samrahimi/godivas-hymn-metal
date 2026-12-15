# StageKit documentation site

[Live site](https://samrahimi.github.io/godivas-hymn-metal/) · [Repository guide](../README.md)

GitHub Pages publishes this directory from `main`. The site uses static files with relative URLs. There is no build step. From the repository root, preview at [localhost:8000](http://127.0.0.1:8000/).

```sh
python3 -m http.server 8000 --directory docs --bind 127.0.0.1
```

## Edit a guide

In [index.html](index.html), pair each article’s `id` with a navigation link such as `href="#scene"`. The links set the page order. [docs.js](docs.js) uses that order for previous and next links, searches the text of the articles, and adds copy buttons to code blocks. Use `<pre data-lang="C++"><code>…</code></pre>` for C++ and omit the attribute for terminal commands. The articles remain readable in sequence when JavaScript is disabled.

[style.css](style.css) defines the light and dark palettes, page layout and mobile navigation. The site serves its own font files under the SIL Open Font License. See [Inter](fonts/inter-OFL.txt) and [Space Grotesk](fonts/space-grotesk-OFL.txt).

## Render the banner and material previews

These are editable StageKit scenes. Run the following on a Metal-capable Mac with Xcode Command Line Tools and FFmpeg. The commands use a fresh temporary directory so you can compare the renders to [media](media) before replacing them.

```sh
out=$(mktemp -d)
echo "$out"
./StageKit/compile examples/shared/banner.cpp -o "$out/banner"
SHUTTER=3 "$out/banner" 2048 1 1 60 1.75 | ffmpeg -v error -f rawvideo \
  -pixel_format bgra -s 2048x1152 -i pipe:0 -frames:v 1 \
  -vf format=yuvj444p -q:v 2 -n "$out/hero.jpg"

./StageKit/compile examples/shared/materials.cpp -o "$out/materials"
"$out/materials" 800 0 4 1 2 | ffmpeg -v error -f rawvideo -s 800x450 \
  -pix_fmt bgra -i pipe:0 -vf crop=560:450 -q:v 2 -start_number 0 \
  -n "$out/sample-%d.jpg"
```

The [banner](../examples/shared/banner.cpp) uses the shared guitarist, dragon and Toronto stage. Each second of the [material scene](../examples/shared/materials.cpp) selects a different surface. Keep the four presets in the same order as the buttons in the [materials guide](https://samrahimi.github.io/godivas-hymn-metal/#scene). Update their `data-mat` values when you change the C++ so the displayed code matches the image.

The [reel](media/reel.mp4) combines the New Year performance and a game replay. Its [captions](media/reel.vtt) follow the cut. The full films are available from [GitHub Releases](https://github.com/samrahimi/godivas-hymn-metal/releases).

The [Bellworks guide](https://samrahimi.github.io/godivas-hymn-metal/#bellworks) shows one complete [marble run](../examples/marble-run/README.md) at normal speed with the controls hidden. The [clip](media/bellworks.mp4) uses the app’s camera and synthesized sound. Each frame covers four simulation ticks at 30 fps. When replacing the clip, update the [poster](media/bellworks.jpg), [captions](media/bellworks.vtt) and chapter times in [index.html](index.html). Each chapter link uses a media fragment such as `#t=15` so it can also open directly in a video player.
