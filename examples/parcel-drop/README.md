# Parcel Drop

![A two-link industrial arm carrying a printed StageKit crate](../../docs/media/depot.jpg)

A five-second shot combines all four [optional StageKit modules](../../StageKit/modules/README.md). Run the commands from the repository root on a Metal-capable Mac with Xcode Command Line Tools.

```sh
./StageKit/live --mesh --physics examples/parcel-drop/Depot.cpp
```

The first physics build downloads and verifies Jolt v5.7.0, then caches the compiled library. [Offline setup](../../StageKit/modules/physics/README.md#first-build) is also available. Press Space to pause, use the arrow keys to step and Escape to close.

## Change the handoff

1. In [Depot.cpp](Depot.cpp), move a key in `path`. The two-bone IK solver adjusts the elbow to put the magnet at the new target.
2. At two seconds, the arm releases a printed [OBJ crate](../../StageKit/modules/mesh/assets/parcel.obj). Change the impulse or the point where it acts to adjust the tumble. Save to see the result at the same preview time.
3. Change the lights, arm components or floor material in [Machine.h](Machine.h). The watcher tracks included project headers. To watch an image too, add `--watch StageKit/modules/mesh/assets/parcel.png`.

Jolt simulates the free fall and bounce at 120 Hz. The example stores three seconds of poses and interpolates them for each camera exposure. Seeking backward, hot reloading and exporting with multiple shutter samples all use the same trajectory. The five-second take restarts with a cut.

## Render the shot

```sh
./StageKit/compile --mesh --physics examples/parcel-drop/Depot.cpp -o /tmp/stagekit-depot
SHUTTER=3 /tmp/stagekit-depot 1920 0 300 60 1.25 | ffmpeg -v error -f rawvideo \
  -pixel_format bgra -s 1920x1080 -framerate 60 -i pipe:0 \
  -vf "scale=out_color_matrix=bt709:out_range=tv:flags=lanczos,format=yuv420p" \
  -color_primaries bt709 -color_trc bt709 -colorspace bt709 \
  -c:v libx264 -threads 4 -preset fast -crf 16 -movflags +faststart -n parcel-drop.mp4
```

The movie is silent. Run [the integration test](test) with `./examples/parcel-drop/test` to compare uncompressed frames across backward seeks.
