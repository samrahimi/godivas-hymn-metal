#pragma once
#include "../../Scene.h"
#include <memory>

// Build with StageKit/compile --mesh. All handles are cheap, shared values.
namespace StageKit::Meshes {
struct Vertex {
    V position, normal;
    float u = 0, v = 0; // OBJ convention, (0, 0) at the bottom left
};
struct Data {
    vector<Vertex> vertices;
    vector<uint32_t> indices; // Counter-clockwise triples
};

// Wavefront positions, normals and UVs. Throws std::runtime_error with the
// filename and line on invalid input. Assign materials explicitly at draw time.
Data loadOBJ(const string &path);

class Texture {
    struct Image;
    std::shared_ptr<Image> image;
    friend class Mesh;

  public:
    Texture() = default;
    explicit Texture(const string &path);
    // 8-bit sRGB, four bytes per pixel, rows from top to bottom. Alpha is ignored.
    Texture(int width, int height, const vector<uint8_t> &rgba);
};

class Mesh {
    struct Geometry;
    std::shared_ptr<Geometry> geometry;

  public:
    // Takes a snapshot. Reuse a Mesh for static geometry. For deformations
    // construct a fresh Mesh per pose. Submitted draws retain their resources.
    explicit Mesh(Data data);
    void draw(M tint = {}, const Texture &map = {}) const;
};
} // namespace StageKit::Meshes
