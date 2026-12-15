# Rigid-body physics

[StageKit](../../README.md) · [Public API](Physics.h) · [Cradle example](Cradle.cpp) · [Tests](check.cpp)

Add `--physics` when a Mac project needs collisions, spinning bodies or joints. The solver runs on the CPU and works without a window. StageKit's core, starter programs, film and game have no dependency on Jolt.

## Try Newton’s cradle

Run these commands from the repository root.

```sh
./StageKit/compile --physics StageKit/modules/physics/Cradle.cpp -o /tmp/stagekit-cradle
/tmp/stagekit-cradle
```

Press Space to restart or Escape to quit. Each ball hangs from a fixed point. Jolt computes the swing, contacts and transfer of momentum. Change the restitution from `.995f` to `.45f` to see the balls lose energy more quickly.

Use the live preview to see edits at a fixed time. Space toggles playback in the preview.

```sh
./StageKit/live --physics --paused --time 1.45 StageKit/modules/physics/Cradle.cpp
```

### First build

[build](build) downloads the [Jolt Physics v5.7.0 archive](https://codeload.github.com/jrouwe/JoltPhysics/tar.gz/refs/tags/v5.7.0) on demand, verifies the pinned SHA-256 before extraction and builds a static library with Xcode Command Line Tools. The download is about 19 MB. Subsequent builds use `StageKit/modules/physics/.build/`. No CMake, package manager or system installation is required.

For an offline first build, set `STAGEKIT_JOLT_ARCHIVE` to a local copy of that same tarball. The build checks its digest too. Jolt’s [MIT license](Jolt-LICENSE.txt) is included for redistribution.

## A falling ball

Save this as `Drop.cpp` in the repository root. `Physics.h` provides the simulation. [Draw.h](Draw.h) adds `apply`, which places a model at a simulated position and orientation.

```cpp
#include <StageKit/modules/physics/Draw.h>
#include <StageKit/Window.h>
using namespace StageKit;

struct Drop : Application {
    Physics::World world;
    Physics::Body marble;

    void start() override {
        world.box({0, -.1f, 0}, {8, .2f, 6}, 0);
        marble = world.sphere({0, 3, 0}, .36f, 1, {.4f, .82f});
    }
    void tick(float) override { world.step(); }
    void draw() override {
        camera({2, 3, 9}, {0, 1.4f, 0});
        box({0, -.1f, 0}, {8, .2f, 6}, M(0x192530, .45f, .28f));
        push();
        Physics::apply(world.pose(marble));
        ball({}, .36f, M(0x34ebc1, .6f, .2f));
        pop();
    }
    void key(int code, bool down, bool repeat) override {
        if (code == 49 && down && !repeat) world.impulse(marble, {0, 4, 0});
        if (code == 53 && down) quit();
    }
};

int main() {
    Drop app;
    return runWindow(app, "Drop");
}
```

```sh
./StageKit/compile --physics Drop.cpp -o /tmp/stagekit-drop
/tmp/stagekit-drop
```

Tap Space to add upward momentum. Each `step()` advances exactly one 120 Hz tick. Keep simulation in `tick` and read the pose in `draw`. Offline callbacks can run multiple times per frame and revisit older times. [Cradle.cpp](Cradle.cpp) advances to the requested tick, resets on backward seeks and loops its preview every minute.

## Working with bodies

Use metres, kilograms and seconds. Gravity defaults to `{0, -9.81f, 0}`. Pass a vector to the world constructor to change it. Body mass defaults to 1 kg. Zero creates static scenery. The optional contact material contains friction and restitution, in that order.

| Method | Effect |
| --- | --- |
| `box(center, fullSize, mass, material)` | Full XYZ dimensions, matching StageKit's box |
| `sphere(center, radius, mass, material)` | A sphere centred on the supplied point |
| `capsule(center, radius, cylinderLength, mass, material)` | Local Y axis, with an extra hemisphere at each end |
| `staticMesh(origin, positions, indices, material)` | One-sided triangles with counterclockwise winding and zero-based indices |
| `pose(body)`, `setPose(body, pose)` | World position and XYZW quaternion, with a `matrix()` helper. Repositioning preserves velocity |
| `velocity(body)`, `setVelocity(body, linear, angular)` | Read linear velocity or set both velocities. Angular velocity defaults to zero in radians per second |
| `impulse(body, deltaMomentum, worldPoint)` | Apply a kick. Omit the point to push through the centre |
| `touched(a, b)` | Was a contact detected in the last physics step? Sleeping bodies can leave the contact cache |
| `link(a, b)`, `joint(a, b, anchor)` | Maintain the initial centre distance or connect at a world-space pivot |
| `detach(body)`, `remove(body)`, `reset()` | Release all attached constraints, remove a body and its constraints, or clear the entire world |

To build a static collider from [mesh data](../mesh/Mesh.h), copy each vertex’s `position` to a `vector<V>` and pass that with `data.indices`. Use the same origin and scale as the rendered model. Add `--mesh` to the compile command if you also use the mesh loader or renderer.

Each world supports up to 2,048 bodies, runs on a single thread and owns its handles. Invalid sizes, contact material values or stale handles throw `std::invalid_argument`. Capacity failures throw `std::runtime_error`. This wrapper uses discrete contacts. Keep displacement per step small compared to the thinnest collider.

## Verify

```sh
./StageKit/modules/physics/test
./StageKit/modules/physics/test --render
```

The first command runs headless checks and compiles the example. The second also uses Metal to render the same moment twice, with a later frame in between, and compares the two images byte for byte.
