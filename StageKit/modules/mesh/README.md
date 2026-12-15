# Meshes and textures

Use `--mesh` for indexed triangles with normals and UVs. The same geometry participates in the live and offline renderer’s reflections, shadows, lighting and depth test. The module uses Apple ImageIO and MetalKit. It requires no third-party packages.

## Try a printed model

Run these commands from the directory containing `StageKit/`.

```sh
./StageKit/live --mesh --watch StageKit/modules/mesh/assets/parcel.png \
  StageKit/modules/mesh/Parcel.cpp
```

Open [Parcel.cpp](Parcel.cpp). Change the material's roughness or the angle of the box and save. To redesign the print, edit [parcel.svg](assets/parcel.svg) and regenerate the [image](assets/parcel.png) with `sips -s format png StageKit/modules/mesh/assets/parcel.svg --out StageKit/modules/mesh/assets/parcel.png`. The preview will reload it.

To build it without the watcher and render a still, run the following with FFmpeg installed.

```sh
./StageKit/compile --mesh StageKit/modules/mesh/Parcel.cpp -o /tmp/stagekit-parcel
/tmp/stagekit-parcel 960 0 1 60 1.5 | ffmpeg -v error -f rawvideo -pixel_format bgra \
  -s 960x540 -i pipe:0 -frames:v 1 -n parcel.png
```

## Import geometry

```cpp
#include <StageKit/modules/mesh/Mesh.h>
using namespace StageKit;

void draw(float seconds) {
    static Meshes::Mesh crate(Meshes::loadOBJ("StageKit/modules/mesh/assets/parcel.obj"));
    static Meshes::Texture print("StageKit/modules/mesh/assets/parcel.png");
    camera({2, 2, 4}, {0, 1, 0}, 24);
    push();
    move(0, 1, 0);
    ry(seconds);
    crate.draw(M(0xffffff, .15, .35), print);
    pop();
}
```

- [loadOBJ](OBJ.cpp) reads a Wavefront OBJ into editable `Meshes::Data`. It handles positive and negative indices, separate UV and normal indices, triangles and convex polygon fans. Missing normals produce flat shading. Missing UVs default to zero.
- Materials are explicit. All faces use the same material per draw. Split objects by material before import. Triangulate concave faces first. External MTL files, glTF and FBX are outside this loader’s scope.
- PNG and JPEG colour maps load from a file. For generated textures, pass `Texture(width, height, rgbaBytes)` with four 8-bit sRGB bytes per pixel, starting at the top left. Unwrap the model with (0, 0) in the bottom left. UVs repeat and mipmaps filter distant detail.
- The sampled colour multiplies the base colour in linear space. Use a white tint to preserve the print. Surfaces are opaque, with metallic, roughness and glow values set per draw. Use opaque input files. There is no alpha blending or normal mapping.
- Files resolve from the current working directory. Missing images and malformed faces throw exceptions. The class retains CPU data and caches uploaded resources for the active Metal device.

## Build your own triangles

Supply positions in local space, nonzero normals and optional UVs. Use 32-bit indices in counterclockwise order as seen from the front.

```cpp
Meshes::Data shape{
    {{{-1, 0, 0}, {0, 0, 1}, 0, 0},
     {{ 1, 0, 0}, {0, 0, 1}, 1, 0},
     {{ 0, 2, 0}, {0, 0, 1}, .5, 1}},
    {0, 1, 2}
};
Meshes::Mesh triangle(shape);
triangle.draw(M(0xffcc66, .55, .3));
```

A [Mesh](Mesh.h) takes a snapshot. Keep static meshes around to reuse their GPU buffers. To animate the vertices, create a mesh from the new pose as in [Pennant.cpp](../animation/Pennant.cpp). The draw queue retains its resources until the next scene reset. A previously submitted frame can finish safely on the GPU.

The [Bellworks marble run](https://samrahimi.github.io/godivas-hymn-metal/#bellworks) builds its rails from the same curves that guide the marble. See [Machine.h](https://github.com/samrahimi/godivas-hymn-metal/blob/main/examples/marble-run/Machine.h) for the sweep and [Chime.h](https://github.com/samrahimi/godivas-hymn-metal/blob/main/examples/marble-run/Chime.h) for the bell.

Run [the tests](test) with `./StageKit/modules/mesh/test`. They check parsing, bad data, actual pixel colours at known UVs, draw lifetimes and scene resets.
