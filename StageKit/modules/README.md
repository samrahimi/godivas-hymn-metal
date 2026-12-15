# Optional StageKit modules

Start with [StageKit](../README.md) on macOS. Add only the pieces a project needs. Run commands from the directory that contains `StageKit/`.

| Module | How to opt in | What it adds |
| --- | --- | --- |
| [Live preview](live/README.md) | `./StageKit/live` | A developer tool that rebuilds C++ on save, checks the first frame and keeps the previous preview through compile errors |
| [Meshes](mesh/README.md) | `--mesh` and [Mesh.h](mesh/Mesh.h) | Wavefront OBJ, custom triangle buffers, UVs and file-backed or generated colour maps |
| [Animation](animation/README.md) | Include [Animation.h](animation/Animation.h) | Keyframes, clip blending, hierarchical skeletons, two-bone IK and CPU skinning |
| [Physics](physics/README.md) | `--physics` and [Physics.h](physics/Physics.h) | A 120 Hz Jolt rigid-body world, collision geometry, contacts, impulses and joints |

## Try the modules

Pick one command. Close the preview with Escape.

```sh
./StageKit/live --draw orbit StageKit/starters/Orbit.cpp
./StageKit/live --game Relay StageKit/starters/Relay.cpp
./StageKit/live --mesh StageKit/modules/mesh/Parcel.cpp
./StageKit/live StageKit/modules/animation/Orrery.cpp
./StageKit/live --mesh StageKit/modules/animation/Pennant.cpp
./StageKit/live --physics StageKit/modules/physics/Cradle.cpp
```

For a complete example using the four together see [Parcel Drop](https://github.com/samrahimi/godivas-hymn-metal/tree/main/examples/parcel-drop).

## What ships

The library and both starters still build without this directory. The [compiler wrapper](../compile) selects optional archives only with their flags. Use `./StageKit/compile` for distribution. There is no watcher or input recorder in a finished app. Copy any asset files you use with the app and resolve them relative to your resources directory.

The first `--physics` build downloads and verifies the pinned Jolt release. Its source and compiled archive live under the ignored `physics/.build/` directory. You can also supply a [local archive](physics/README.md#first-build). Include the [Jolt license](physics/Jolt-LICENSE.txt) when distributing a physics build.

## Tests

- `./StageKit/test` runs the existing core checks with no optional dependencies.
- `./StageKit/modules/test` opts into all four modules, including the Jolt build. The preview tests use Python 3. Add `--window` to exercise a real preview window as well.
- Each module also has its own `test` script. Use `./StageKit/modules/animation/test --cpu` for just the curve, skeleton, IK and skinning checks.
