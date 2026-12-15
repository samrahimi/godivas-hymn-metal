#pragma once
#include "../../Vector.h"
#include <memory>

namespace StageKit::Physics {

// Handles belong to one world and expire on removal or reset.
struct Body {
    uint64_t id = 0;
};
struct Material {
    float friction = .5f;
    float restitution = 0; // 0 = inelastic, 1 = elastic
};
struct Pose {
    V position;
    F4 rotation{0, 0, 0, 1}; // Unit quaternion, XYZW.

    Mat matrix() const {
        Mat m = simd_matrix4x4(simd_quaternion(rotation));
        m.columns[3] = position.f(1);
        return m;
    }
};

// A single-threaded rigid-body world. Call step once per Application::tick.
// Sizes are in metres, masses in kilograms. A mass of zero makes a static body.
class World {
  public:
    explicit World(V gravity = {0, -9.81f, 0});
    ~World();
    void reset(); // Keep gravity. Remove all bodies and joints.
    void step();  // Always one 1/120 second tick.

    Body box(V center, V fullSize, float mass = 1, Material = {});
    Body sphere(V center, float radius, float mass = 1, Material = {});
    Body capsule(V center, float radius, float cylinderLength, float mass = 1, Material = {});
    // Local-space triangles wound counterclockwise, solid on their front side only.
    Body staticMesh(V origin, const vector<V> &vertices, const vector<uint32_t> &indices, Material = {});
    void remove(Body);

    Pose pose(Body) const;
    void setPose(Body, Pose);
    V velocity(Body) const;
    void setVelocity(Body, V linear, V angular = {});
    void impulse(Body, V impulse);
    void impulse(Body, V impulse, V worldPoint);
    bool touched(Body, Body) const; // Contact in the most recent step.

    void link(Body, Body);                // Preserve the current distance between centres.
    void joint(Body, Body, V worldAnchor); // Ball and socket.
    void detach(Body);                    // Remove all constraints attached to this body.

  private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
} // namespace StageKit::Physics
