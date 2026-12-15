# Animation and rigging

Create a pose for any point in time, attach rigid parts to joints, or deform a mesh with the same pose. This header-only C++17 module adds no build flags or third-party dependencies. Include [Animation.h](Animation.h) to use it with a StageKit scene. For headless code, [Tracks.h](Tracks.h), [Rig.h](Rig.h) and [Skin.h](Skin.h) can each be used separately.

## Try the clockwork arm

[Orrery.cpp](Orrery.cpp) animates the path of a miniature solar system. Two-bone inverse kinematics (IK) moves the shoulder and elbow to reach it. A rotation track tilts the inner rings independently. From the project root, render a still on a Metal-capable Mac with FFmpeg.

```sh
./StageKit/compile StageKit/modules/animation/Orrery.cpp -o orrery
./orrery 1280 1.33 1 60 1.5 | ffmpeg -v error -f rawvideo -pixel_format bgra \
  -s 1280x720 -i pipe:0 -frames:v 1 -n orrery.png
```

For a live preview run `./StageKit/live StageKit/modules/animation/Orrery.cpp`. Change the second point of `path` to move the highest part of the arc. Recompile and export all six seconds.

```sh
SHUTTER=3 ./orrery 1280 0 180 30 1.5 | ffmpeg -v error -f rawvideo -pixel_format bgra \
  -s 1280x720 -framerate 30 -i pipe:0 -c:v libx264 -pix_fmt yuv420p -n orrery.mp4
```

## Keyframes and clips

Times are in seconds and angles in radians. Each key specifies the interpolation **to the next key**. Choose `Interpolation::Step` to hold, `Linear` for constant speed, or `Smooth` for an ease in and out. Rotation keys use shortest-arc spherical interpolation. Insert intermediate keys for a full turn.

```cpp
#include <StageKit/modules/animation/Animation.h>
using namespace StageKit;
using namespace StageKit::Animation;

Track<float> pulse{{0, .3f, Interpolation::Smooth}, {1, 2.f}};
Track<V> path{{0, {1, 1, 0}}, {1, {1, 2, .5}}};
Track<Quat> tilt{{0, axisAngle({0, 1, 0}, 0)}, {1, axisAngle({0, 1, 0}, 1.2f)}};
```

Use `pulse.sample(t)` to clamp to the endpoints, `pulse.sample(t, Wrap::Loop)` to repeat or `pulse.sample(t, Wrap::PingPong)` to reverse on each pass. Negative times work too. Calling `pulse.set({1, 3.f})` replaces the key at one second. Keys are sorted on insertion. Sampling an empty track throws.

## Pose an arm

Add parents before children. A joint's position, quaternion and positive uniform scale are relative to its parent. `-1` denotes a root. Keep the rig and keyframe data between draws. To make offline sampling seekable, start each frame from the rest pose or a sampled clip.

```cpp
Skeleton rig;
int shoulder = rig.add(-1, {{0, 1, 0}});
int elbow = rig.add(shoulder, {{1, 0, 0}});
int wrist = rig.add(elbow, {{1, 0, 0}});
Clip wave{2, {{wrist, {}, tilt}}};

void drawArm(float seconds) {
    Pose pose = wave.sample(rig.rest(), seconds, Wrap::PingPong);
    V target = path.sample(seconds, Wrap::PingPong);
    rig.solveIK(pose, wrist, target, {0, 4, 0});
    auto joints = rig.world(pose);
    tube(point(joints[shoulder]), point(joints[elbow]), .06, 0x324266);
    tube(point(joints[elbow]), point(joints[wrist]), .06, 0x324266);
    push();
    apply(joints[wrist]);
    ring({}, .24, .04, M(0xffbf44, .6, .2, pulse.sample(seconds, Wrap::PingPong)));
    pop();
}
```

- A `Clip` has a duration and a list of channels, each containing a joint index and optional position, rotation and scale tracks. Unkeyed properties come from the supplied base pose. All channels wrap together. Here `tilt` holds its last key until the clip reverses.
- Use `blend(poseA, poseB, weight)` to crossfade two local poses from the same rig. A weight of zero selects A and one selects B.
- `solveIK` modifies the rotations of the tip's parent and grandparent. The target and pole are points in the skeleton's model space. The pole picks the side on which the elbow bends. An unreachable target returns `false` and produces the closest pose without stretching either link. Use nonzero link lengths. The solver has no joint limits.
- `world` returns model-space matrices. `point(joints[wrist], {0, .2, 0})` transforms a local offset. `apply` composes a joint matrix with the outer StageKit transform so an entire character can move as a unit.

## Skin a mesh

[Pennant.cpp](Pennant.cpp) is a three-second loop. The flag starts as a flat grid. A chain of 17 joints carries a wave from the flagpole to the free edge, with two weighted influences per vertex. Skinning moves the highlights with the folds while the starry backdrop stays in place. The StageKit mark and gold trim come from a procedural RGBA texture.

```sh
./StageKit/live --mesh StageKit/modules/animation/Pennant.cpp
```

To render an individual frame instead, compile the same file with the mesh module.

```sh
./StageKit/compile --mesh StageKit/modules/animation/Pennant.cpp -o pennant
./pennant 1280 .5 1 60 1.5 | ffmpeg -v error -f rawvideo -pixel_format bgra \
  -s 1280x720 -i pipe:0 -frames:v 1 -n pennant.png
```

Use the optional [mesh module](../mesh/Mesh.h) with `./StageKit/compile --mesh` to draw this function's result. Supply one weight record per vertex in the original model. For example, `Weights{{shoulder, elbow}, {.75f, .25f}}` attaches a vertex to two bones. OBJ stores the surface geometry. Define joints and weights separately in code.

```cpp
#include <StageKit/modules/mesh/Mesh.h>

void drawSkin(const Meshes::Data &bind, const vector<Weights> &weights,
              const Pose &pose, const Meshes::Texture &map) {
    Meshes::Data posed;
    posed.indices = bind.indices;
    skin(bind.vertices, posed.vertices, weights, rig.palette(pose));
    Meshes::Mesh(std::move(posed)).draw({}, map);
}
```

`palette` combines each posed joint with its inverse bind matrix. CPU linear-blend skinning uses up to four joint indices and nonnegative weights per vertex. Their sum must be positive and is normalized automatically. The inverse transpose of the blended matrix transforms normals. A singular blend falls back to the strongest joint. UVs and other vertex attributes are preserved. Keep the input geometry unchanged across frames.

## Test

Run `./StageKit/modules/animation/test --cpu` for keyframes, blending, hierarchy, arm reach and skinning. Run `./StageKit/modules/animation/test` to additionally compile the orrery and verify that rendering one pose, jumping to another and returning produces identical pixels. Include the skinned flag in that check with `./StageKit/modules/animation/test --mesh`.
