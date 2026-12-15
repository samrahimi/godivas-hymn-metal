# Live C++ preview

[StageKit](../../README.md) · [Scene example](Pulse.cpp) · [Game example](../../starters/Relay.cpp)

Edit a scene or a keyboard game in your usual editor. Save to compile in the background while the last good version keeps running. The window switches revisions only after the new process has returned a complete Metal frame. Compiler diagnostics stay in the terminal.

The optional [live command](../../live) requires a Metal-capable Mac and Xcode Command Line Tools. Run the commands below from the directory containing `StageKit/`. The preview host, watcher and worker are separate from the library. Shipping a StageKit game adds none of them to the app.

## Change a scene

```sh
./StageKit/live StageKit/modules/live/Pulse.cpp
```

Try replacing `0x12eee4` with `0xff2859` in [Pulse.cpp](Pulse.cpp). Pause with **Space** and change the `height` equation to compare revisions at the same instant. **Left** and **Right** step one frame at 60 fps, **R** rewinds, **B** forces a rebuild, and **Esc** exits.

A scene needs one free function. The host resets the scene and sets `StageKit::t` before each call. Keep poses a function of time so the preview can seek freely.

```cpp
#include <StageKit/Scene.h>
using namespace StageKit;

void draw(float seconds) {
    camera({0, 2, 6}, {0, 1, 0});
    ball({0, 1 + .3f * sinf(3 * seconds), 0}, .7, M(0x12eee4, .4, .2));
}
```

An existing `main` can stay in the file. The preview skips it. Use `--draw` to select a different function and `--time` to start at a specific second.

```sh
./StageKit/live --draw orbit --paused --time .82 StageKit/starters/Orbit.cpp
./StageKit/live StageKit/modules/animation/Orrery.cpp
./StageKit/live --mesh --watch StageKit/modules/mesh/assets/parcel.png \
  --watch StageKit/modules/mesh/assets/parcel.obj StageKit/modules/mesh/Parcel.cpp
./StageKit/live --physics StageKit/modules/physics/Cradle.cpp
```

Clang lists the scene’s included project headers for the watcher. Use one `--watch` per additional file, including textures and meshes loaded at runtime. Relative asset paths start in the directory where you ran the command. The [physics module](../physics/) downloads and builds Jolt on first use.

## Change a game

```sh
./StageKit/live --game Relay StageKit/starters/Relay.cpp
```

Steer with **WASD** or the arrow keys. Change the gold material in [Relay.cpp](../../starters/Relay.cpp) and save. The marble stays on course. Change its speed instead and watch the same input produce a different trajectory. **Space** is Relay’s own reset key. Use **Cmd-P** to pause the preview, **Cmd-B** to rebuild, and **Esc** to close.

Pass the name of a default-constructible [Application](../../Window.h) subclass. The preview runs `start`, forwards keyboard events through `dispatchKey`, advances `tick` at 120 Hz and calls `draw` and `paintUI`. It holds keyboard events in memory with the tick at which each occurred. A replacement worker starts fresh, replays those events to the current tick, then takes over. A running worker receives only new events.

This works best when state changes come from input and fixed ticks with repeatable random seeds. External files, network activity, wall time, audio playback and draw-time side effects can change the outcome. Game replay work grows with session length. Restart the command to clear the history. Use the regular `runWindow` host for pointer and focus callbacks, `frame`, app-driven quit and complete gameplay testing.

## Watch a single frame without a window

```sh
./StageKit/live --headless preview.png --time 1.234 --width 960 StageKit/modules/live/Pulse.cpp
```

Each successful build atomically replaces the named PNG. This mode still needs Metal. It keeps watching until **Ctrl-C** and leaves the previous image intact if compilation or the first frame fails. Use a dedicated output name. The default width is 960 pixels at 16:9. `--width` accepts 64–3840 pixels.

## How it works

[Preview.mm](Preview.mm) owns the clock and the window. [Build.h](Build.h) invokes the normal compiler wrapper for each edit, with the [scene adapter](Scene.cpp) and a precompiled [worker](Worker.mm). The scene runs as ordinary native code with your permissions. Only preview trusted source. A private socket carries frame times, keyboard events and the rendered BGRA image. Discarding a revision frees the old process, its C++ globals and Metal resources. The worker has a ten-second frame response timeout.

This is a development preview. Pixel readback and interprocess copies cost time. Use the normal game executable for performance measurements and the offline renderer for supersampling and film export. The launcher compiles the worker object once per preview session. Stop the session before changing the engine’s type layouts, binary interface or the preview host, then restart it to rebuild that object.

Run the tests with Python 3 and Metal. The second command also opens a short-lived native window.

```sh
./StageKit/modules/live/test
./StageKit/modules/live/test --window
```
