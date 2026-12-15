#pragma once

#include "Tracks.h"

namespace StageKit::Animation {

// Joint-local translation, rotation and uniform scale, applied as T * R * S.
struct Transform {
    V position{};
    Quat rotation = simd_quaternion(0.f, 0.f, 0.f, 1.f);
    float scale = 1;

    Mat matrix() const {
        if (detail::checked(scale) <= 0) throw std::invalid_argument("Joint scale must be positive");
        Mat result = simd_matrix4x4(detail::checked(rotation));
        for (int i = 0; i < 3; ++i) result.columns[i] *= scale;
        result.columns[3] = detail::checked(position).f(1);
        return result;
    }
};

using Pose = vector<Transform>;
inline V point(Mat m, V p = {}) { return V(simd_mul(m, p.f(1)).xyz); }

// Blend local transforms so a rotating bone keeps its length.
inline Pose blend(const Pose &a, const Pose &b, float weight) {
    if (a.size() != b.size()) throw std::invalid_argument("Different pose sizes");
    Pose result(a.size());
    float f = sat(detail::checked(weight));
    for (size_t i = 0; i < a.size(); ++i) {
        result[i] = {mix(a[i].position, b[i].position, f),
                     simd_slerp(detail::checked(a[i].rotation), detail::checked(b[i].rotation), f),
                     mix(a[i].scale, b[i].scale, f)};
    }
    return result;
}

struct Channel {
    int joint;
    Track<V> position{};
    Track<Quat> rotation{};
    Track<float> scale{};
};

struct Clip {
    float duration;
    vector<Channel> channels;

    Pose sample(Pose base, float seconds, Wrap wrap = Wrap::Clamp) const {
        if (detail::checked(duration) <= 0) throw std::invalid_argument("Invalid clip length");
        float t = detail::wrapTime(seconds, 0, duration, wrap);
        for (const auto &channel : channels) {
            auto &local = base.at(channel.joint);
            if (!channel.position.empty()) local.position = channel.position.sample(t);
            if (!channel.rotation.empty()) local.rotation = channel.rotation.sample(t);
            if (!channel.scale.empty()) local.scale = channel.scale.sample(t);
        }
        return base;
    }
};

class Skeleton {
    vector<int> parents;
    Pose bind;
    vector<Mat> inverseBind;

  public:
    int add(int parent, Transform local = {}) {
        int id = int(bind.size());
        if (parent < -1 || parent >= id) throw std::invalid_argument("Add a joint after its parent");
        Mat inv = simd_inverse(local.matrix());
        if (parent != -1) inv = simd_mul(inv, inverseBind[parent]);
        parents.push_back(parent);
        bind.push_back(local);
        inverseBind.push_back(inv);
        return id;
    }
    Pose rest() const { return bind; }
    vector<Mat> world(const Pose &pose) const {
        if (pose.size() != bind.size()) throw std::invalid_argument("Pose does not fit skeleton");
        vector<Mat> result(pose.size());
        for (size_t i = 0; i < pose.size(); ++i) {
            result[i] = pose[i].matrix();
            if (parents[i] != -1) result[i] = simd_mul(result[parents[i]], result[i]);
        }
        return result;
    }
    // Each matrix takes bind-space vertices directly into posed model space.
    vector<Mat> palette(const Pose &pose) const {
        auto matrices = world(pose);
        for (size_t i = 0; i < matrices.size(); ++i)
            matrices[i] = simd_mul(matrices[i], inverseBind[i]);
        return matrices;
    }

    // Aim the two links ending at tip. The pole is a point on the desired elbow side.
    // Both inputs are in the same space as world(). Return false for a clamped reach.
    bool solveIK(Pose &pose, int tip, V target, V pole) const {
        if (pose.size() != bind.size()) throw std::invalid_argument("Pose does not fit skeleton");
        int mid = parents.at(tip);
        if (mid < 0 || parents[mid] < 0) throw std::invalid_argument("IK needs three joints");
        int root = parents[mid];

        // Solve in the shoulder parent's coordinates, including its animated scale.
        Mat parent = matrix_identity_float4x4;
        for (int j = parents[root]; j >= 0; j = parents[j]) parent = simd_mul(pose[j].matrix(), parent);
        Mat inverse = simd_inverse(parent);
        V origin = pose[root].position;
        V goal = detail::checked(point(inverse, target) - origin);
        V bend = detail::checked(point(inverse, pole) - origin);
        float a = detail::checked(len(pose[mid].position) * pose[root].scale);
        float b = detail::checked(len(pose[tip].position) * pose[root].scale * pose[mid].scale);
        if (min(a, b) < 1.e-6f) throw std::invalid_argument("IK needs two nonzero bones");

        // Intersect spheres around the shoulder and wrist, then select the point
        // on that circle nearest the pole. Use a stable plane for collinear input.
        float distance = detail::checked(len(goal));
        float d = clamp(distance, fabsf(a - b), a + b);
        auto perpendicular = [](V v) {
            return norm(cross(v, fabsf(v.y) < .9f ? V(0, 1, 0) : V(1, 0, 0)));
        };
        V aim = distance > 0 ? goal / distance : V(1, 0, 0);
        if (distance == 0 && len(bend) > 1.e-6f) aim = perpendicular(norm(bend));
        V side = bend - aim * dot(bend, aim);
        side = len(side) < 1.e-6f * max(1.f, len(bend)) ? perpendicular(aim) : norm(side);
        float x = d == 0 ? 0 : .5f * (d + (a - b) * (a + b) / d);
        float h = sqrtf(max(0.f, (a - x) * (a + x)));
        V upper = aim * x + side * h;
        V lower = aim * d - upper;

        // Swing each link in its own parent's frame, preserving its existing twist.
        auto swing = [](Quat q, V bone, V desired) {
            F3 start = simd_act(q, norm(bone).f().xyz);
            Quat delta = simd_quaternion(start, norm(desired).f().xyz);
            return simd_normalize(simd_mul(delta, q));
        };
        Quat shoulder = swing(detail::checked(pose[root].rotation), pose[mid].position, upper);
        V localLower(simd_act(simd_conjugate(shoulder), lower.f().xyz));
        Quat elbow = swing(detail::checked(pose[mid].rotation), pose[tip].position, localLower);
        pose[root].rotation = shoulder;
        pose[mid].rotation = elbow;
        return d == distance;
    }
};
} // namespace StageKit::Animation
