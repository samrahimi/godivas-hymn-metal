#include "Physics.h"
#include "../../Game.h"
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/JobSystemSingleThreaded.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Collision/Shape/MeshShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Constraints/DistanceConstraint.h>
#include <Jolt/Physics/Constraints/PointConstraint.h>
#include <atomic>
#include <stdexcept>
#include <unordered_map>

namespace StageKit::Physics {
namespace {
// Register once, before allocating the first world. Destruction follows the last world.
struct Runtime {
    Runtime() {
        JPH::RegisterDefaultAllocator();
        JPH::Factory::sInstance = new JPH::Factory();
        JPH::RegisterTypes();
    }
    ~Runtime() {
        JPH::UnregisterTypes();
        delete JPH::Factory::sInstance;
        JPH::Factory::sInstance = nullptr;
    }
};

// Layer 0 = static, layer 1 = moving. Skip static/static pairs in both filters.
struct Layers final : JPH::BroadPhaseLayerInterface, JPH::ObjectVsBroadPhaseLayerFilter,
                      JPH::ObjectLayerPairFilter {
    unsigned GetNumBroadPhaseLayers() const override { return 2; }
    JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer l) const override {
        return JPH::BroadPhaseLayer(l);
    }
    bool ShouldCollide(JPH::ObjectLayer a, JPH::BroadPhaseLayer b) const override {
        return a || b.GetValue();
    }
    bool ShouldCollide(JPH::ObjectLayer a, JPH::ObjectLayer b) const override { return a || b; }
};

JPH::Vec3 vec(V v) {
    if (!std::isfinite(v.x) || !std::isfinite(v.y) || !std::isfinite(v.z))
        throw std::invalid_argument("Physics vectors must be finite");
    return {v.x, v.y, v.z};
}
V vectorOf(JPH::Vec3 v) {
    return {v.GetX(), v.GetY(), v.GetZ()};
}
void checkSize(float n) {
    if (!(n > 0 && std::isfinite(n))) throw std::invalid_argument("Expected a positive finite size");
}
} // namespace

struct World::Impl {
    Layers layers;
    JPH::JobSystemSingleThreaded jobs{JPH::cMaxPhysicsJobs};
    JPH::TempAllocatorImplWithMallocFallback temp{1024 * 1024};
    JPH::PhysicsSystem system;
    JPH::BodyInterface &bodies;
    std::unordered_map<uint64_t, JPH::BodyID> ids;

    explicit Impl(V gravity) : bodies(system.GetBodyInterface()) {
        system.Init(2048, 1, 8192, 4096, layers, layers, layers);
        auto tuning = system.GetPhysicsSettings();
        tuning.mPenetrationSlop = .002f; // Keep small props visibly above thin surfaces.
        system.SetPhysicsSettings(tuning);
        system.SetGravity(vec(gravity));
    }

    JPH::BodyID id(Body h, bool moving = false) const {
        auto it = ids.find(h.id);
        if (it == ids.end()) throw std::invalid_argument("Body does not belong to this world");
        if (moving && bodies.GetMotionType(it->second) == JPH::EMotionType::Static)
            throw std::invalid_argument("Expected a dynamic body");
        return it->second;
    }

    Body add(V center, JPH::ShapeRefC shape, float mass, Material mat) {
        if (!std::isfinite(mass) || mass < 0 || !std::isfinite(mat.friction) || mat.friction < 0 ||
            !(mat.restitution >= 0 && mat.restitution <= 1))
            throw std::invalid_argument("Invalid mass, friction or restitution");
        bool moving = mass > 0;
        auto motion = moving ? JPH::EMotionType::Dynamic : JPH::EMotionType::Static;
        JPH::BodyCreationSettings settings(shape, vec(center), JPH::Quat::sIdentity(), motion, moving);
        settings.mFriction = mat.friction;
        settings.mRestitution = mat.restitution;
        if (moving) {
            settings.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateInertia;
            settings.mMassPropertiesOverride.mMass = mass;
        }
        auto activation = moving ? JPH::EActivation::Activate : JPH::EActivation::DontActivate;
        auto body = bodies.CreateAndAddBody(settings, activation);
        if (body.IsInvalid()) throw std::runtime_error("World body capacity exceeded");
        static std::atomic<uint64_t> next{1};
        Body handle{next.fetch_add(1)};
        ids.emplace(handle.id, body);
        return handle;
    }

    void connect(Body a, Body b, const JPH::TwoBodyConstraintSettings &settings) {
        auto x = id(a), y = id(b);
        if (x == y || (bodies.GetMotionType(x) == JPH::EMotionType::Static &&
                       bodies.GetMotionType(y) == JPH::EMotionType::Static))
            throw std::invalid_argument("A joint needs different bodies including a dynamic body");
        auto joint = bodies.CreateConstraint(&settings, x, y);
        system.AddConstraint(joint);
        bodies.ActivateConstraint(joint);
    }
};

World::World(V gravity) {
    static Runtime runtime;
    impl = std::make_unique<Impl>(gravity);
}
World::~World() = default;
void World::reset() {
    impl = std::make_unique<Impl>(vectorOf(impl->system.GetGravity()));
}
void World::step() {
    if (impl->system.Update(Clock::step, 1, &impl->temp, &impl->jobs) != JPH::EPhysicsUpdateError::None)
        throw std::runtime_error("Physics contact capacity exceeded");
}
Body World::box(V center, V size, float mass, Material mat) {
    checkSize(size.x);
    checkSize(size.y);
    checkSize(size.z);
    // Leave a nonzero inner core even for boxes thinner than Jolt's default rounded edge.
    float bevel = min(JPH::cDefaultConvexRadius, .1f * min({size.x, size.y, size.z}));
    return impl->add(center, new JPH::BoxShape(vec(size * .5f), bevel), mass, mat);
}
Body World::sphere(V center, float radius, float mass, Material mat) {
    checkSize(radius);
    return impl->add(center, new JPH::SphereShape(radius), mass, mat);
}
Body World::capsule(V center, float radius, float length, float mass, Material mat) {
    checkSize(radius);
    checkSize(length);
    return impl->add(center, new JPH::CapsuleShape(length * .5f, radius), mass, mat);
}
Body World::staticMesh(V origin, const vector<V> &vertices, const vector<uint32_t> &indices, Material mat) {
    if (indices.empty() || indices.size() % 3 != 0) throw std::invalid_argument("Expected triangle indices");
    JPH::VertexList points;
    JPH::IndexedTriangleList triangles;
    for (V v : vertices) {
        (void)vec(v); // Reject invalid data before Jolt sanitizes or indexes the mesh.
        points.emplace_back(v.x, v.y, v.z);
    }
    for (auto i : indices)
        if (i >= points.size()) throw std::invalid_argument("Mesh index outside vertex array");
    for (size_t i = 0; i < indices.size(); i += 3)
        triangles.emplace_back(indices[i], indices[i + 1], indices[i + 2], 0);
    JPH::MeshShapeSettings mesh(std::move(points), std::move(triangles));
    auto result = mesh.Create();
    if (result.HasError()) throw std::invalid_argument(result.GetError().c_str());
    return impl->add(origin, result.Get(), 0, mat);
}
void World::remove(Body b) {
    auto id = impl->id(b);
    detach(b);
    impl->bodies.RemoveBody(id);
    impl->bodies.DestroyBody(id);
    impl->ids.erase(b.id);
}
Pose World::pose(Body b) const {
    JPH::RVec3 p;
    JPH::Quat q;
    impl->bodies.GetPositionAndRotation(impl->id(b), p, q);
    return {vectorOf(p), {q.GetX(), q.GetY(), q.GetZ(), q.GetW()}};
}
void World::setPose(Body b, Pose pose) {
    F4 q = pose.rotation;
    float length = simd_length(q);
    checkSize(length);
    q /= length;
    impl->bodies.SetPositionAndRotation(impl->id(b), vec(pose.position), JPH::Quat(q.x, q.y, q.z, q.w),
                                        JPH::EActivation::Activate);
}
V World::velocity(Body b) const {
    return vectorOf(impl->bodies.GetLinearVelocity(impl->id(b)));
}
void World::setVelocity(Body b, V linear, V angular) {
    impl->bodies.SetLinearAndAngularVelocity(impl->id(b, true), vec(linear), vec(angular));
}
void World::impulse(Body b, V amount) {
    impl->bodies.AddImpulse(impl->id(b, true), vec(amount));
}
void World::impulse(Body b, V amount, V point) {
    impl->bodies.AddImpulse(impl->id(b, true), vec(amount), vec(point));
}
bool World::touched(Body a, Body b) const {
    return impl->system.WereBodiesInContact(impl->id(a), impl->id(b));
}
void World::link(Body a, Body b) {
    JPH::DistanceConstraintSettings link;
    link.mPoint1 = impl->bodies.GetPosition(impl->id(a));
    link.mPoint2 = impl->bodies.GetPosition(impl->id(b));
    impl->connect(a, b, link);
}
void World::joint(Body a, Body b, V anchor) {
    JPH::PointConstraintSettings joint;
    joint.mPoint1 = joint.mPoint2 = vec(anchor);
    impl->connect(a, b, joint);
}
void World::detach(Body b) {
    auto id = impl->id(b);
    // Both supported joint types are TwoBodyConstraints. GetConstraints returns a snapshot.
    for (const auto &joint : impl->system.GetConstraints()) {
        auto pair = static_cast<JPH::TwoBodyConstraint *>(joint.GetPtr());
        if (pair->GetBody1()->GetID() == id || pair->GetBody2()->GetID() == id) {
            impl->bodies.ActivateConstraint(pair);
            impl->system.RemoveConstraint(pair);
        }
    }
}
} // namespace StageKit::Physics
