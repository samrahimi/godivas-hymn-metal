# StageKit

StageKit is a C++17 library for building 3D animations and small native games on a Mac. Both use the same Metal renderer. You can write an entire project in ordinary C++ and leave the Apple framework code inside the library.

You need a Metal-capable Mac and Xcode Command Line Tools. FFmpeg is only needed to encode images or video from the raw frame stream. The examples use a system font and have no external asset dependencies.

## Make a game

From the directory containing `StageKit/`, copy the starter into a fresh project. Use an unused folder name.

```sh
mkdir MyGame
cp StageKit/examples/Relay.cpp MyGame/main.cpp
./StageKit/compile MyGame/main.cpp -o MyGame/play
./MyGame/play
```

[Relay](examples/Relay.cpp) is a playable five-target marble course. Steer with **WASD** or the **arrow keys**, **Space** resets the course and **Escape** exits. Try changing the coordinates in `course` or the acceleration in `tick`.

A game derives from [Application](Window.h). Call `runWindow(game, "Title")` on the main thread. The window runs the following callbacks.

- `start()` runs once after graphics initialization.
- `tick(float dt)` advances the simulation in steps of 1/120 second. Call `movementKeys().direction()` for a normalized movement vector in the XZ plane.
- `draw()` builds a new 3D scene. The window clears the previous draw list and sets `StageKit::t` to the simulation time before each call.
- `paintUI(CGContextRef)` optionally draws a screen overlay. The origin is at the top left of a logical 1600 × 900 canvas, independent of window size.
- `key`, `button`, `pointer`, `scroll` and `focus` receive native input. Key values are macOS virtual key codes. `held(code)` reads continuous input. Queue one-shot actions in `key` and consume them on the next tick.

Keep gameplay in a separate C++ type if you want to run it in tests or replays. [Game.h](Game.h) supplies a fixed-step clock, input, floor bounds, deterministic random numbers, distance checks and particles. It can be used alone, without creating a window or linking Metal.

## Make an animation

[Orbit](examples/Orbit.cpp) draws a rotating mechanical sculpture. Its only input is time in seconds. Try changing the rings, their rotation speeds or the camera.

```sh
mkdir MyFilm
cp StageKit/examples/Orbit.cpp MyFilm/main.cpp
./StageKit/compile MyFilm/main.cpp -o MyFilm/render
./MyFilm/render 960 0.82 | ffmpeg -v error -f rawvideo -pixel_format bgra \
  -s 960x540 -i pipe:0 -frames:v 1 -n MyFilm/still.png
```

To export a six-second loop at 1080p with two samples per frame, run the following from the same directory.

```sh
SHUTTER=2 ./MyFilm/render 1920 0 180 30 1.25 | ffmpeg -v error -f rawvideo \
  -pixel_format bgra -s 1920x1080 -framerate 30 -i pipe:0 \
  -c:v libx264 -pix_fmt yuv420p -movflags +faststart -n MyFilm/orbit.mp4
```

[Offline.h](Offline.h) exposes `renderCLI` for these commands and `renderFrames` for programmatic use. The positional arguments are width, start time, frame count, frames per second and spatial supersampling. Optional trailing timestamps override the start time for each frame. `SHUTTER` controls temporal sampling from 1 to 6. Use a function of absolute time so a shot can be evaluated repeatedly or out of order.

The renderer streams BGRA pixels to standard output. Keep diagnostics on standard error. Send audio separately to the encoder if needed.

## Draw a scene

Include `<StageKit/Scene.h>`. Coordinates are right-handed with Y up. Set the camera before creating shapes so the mesh detail follows the viewing distance. Here is a complete drawing callback for either host, assuming `using namespace StageKit`.

```cpp
void drawObject(float seconds) {
    camera({0, 3, 8}, {0, 1, 0}, 35);
    box({0, -.2, 0}, {14, .4, 12}, M(0x192235, .48, .24));
    push();
    move(0, 1.35, 0);
    ry(seconds);
    ring({}, 1, .085, M(0xf0ab46, .85, .2));
    ball({}, .38, M(0x36e7f7, .1, .24, 2));
    pop();
}
```

- `M(0xRRGGBB, metallic, roughness, glow)` controls the finish. A hex colour alone uses the defaults. The reflective floor is an upward-facing surface at Y = 0.
- `box` takes full dimensions and an optional bevel radius. `ball` takes a radius or three radii. `rod`, `tube` and `cone` take endpoints. `ring` lies in the XY plane.
- Pair `push()` and `pop()` around local groups. Move, rotate with `rx/ry/rz` in radians, or apply positive scales.
- `label(text, center, width, height, material, fontSlot)` draws ASCII text facing +Z. [AtlasConfig](Atlas.h) accepts seven system or file-backed typefaces and an optional vector drawing callback. No font files are required by default.
- `cam` controls lighting, focus, exposure, fog, stars and lens effects. `beam` adds a light shaft. The renderer supports up to 20 shafts per scene.

## Reuse and extend the library

You can copy just the `StageKit/` source directory to another project or invoke its `compile` script by absolute path from any working directory. Preserve the directory name for the example include paths. The script accepts extra C++ and Objective-C++ files and compiler flags. It incrementally builds `.build/libStageKit.a` and links the client against Apple frameworks. The Metal source is embedded during the build and compiled by Metal at startup. Rerun the compile command after changing shaders or C++ code.

| Component | Where to edit |
| --- | --- |
| Vectors and material colours | [Vector.h](Vector.h) |
| Primitives, camera and scene state | [Scene.h](Scene.h) |
| Procedural meshes and text | [Mesh.h](src/Mesh.h), [FontAtlas.h](src/FontAtlas.h) |
| Shared render passes | [Pipeline.mm](src/Pipeline.mm), [film.metal](film.metal) |
| Interactive presentation and capture | [Renderer.h](Renderer.h), [Renderer.mm](Renderer.mm), [Screen.metal](Screen.metal) |
| Animation sampling and streaming | [Offline.mm](Offline.mm) |
| Window, input and simulation | [Window.mm](Window.mm), [Game.h](Game.h) |
| PCM effects and music | [Audio.h](Audio.h), [Audio.mm](Audio.mm) |

The current renderer uses a single active scene and font atlas layout. Build scenes serially. Both hosts use a 16:9 camera. The live window preserves this aspect ratio with letterboxing. The simulation can maintain multiple independent worlds and draw them in turn.

`AudioBank` mixes up to 32 mono 44.1 kHz clips on 16 voices. Append a final zero to each clip as the interpolation endpoint. Trigger effects with `play(index)`. Use `AudioOutput::start` for live playback or call `AudioBank::render` yourself for offline audio. Only one consumer should render a given bank.

## Test

```sh
./StageKit/test --cpu     # Simulation and audio, no GPU or audio device opened
./StageKit/test           # Also builds both examples and checks Metal output
./StageKit/test --window  # Also opens and closes a short native window test
```
