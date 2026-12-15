#pragma once

#include "Rig.h"

namespace StageKit::Animation {
struct Weights {
    std::array<int, 4> joints{};
    std::array<float, 4> weights{};
};

// Blend up to four joint matrices per vertex. Preserve UVs and other attributes.
// Input is immutable bind-space geometry. Output can reuse last frame's storage.
template <class Vertex>
void skin(const vector<Vertex> &bind, vector<Vertex> &output, const vector<Weights> &weights,
          const vector<Mat> &palette) {
    if (weights.size() != bind.size()) throw std::invalid_argument("Expected weights for each vertex");
    output.resize(bind.size());
    for (size_t i = 0; i < bind.size(); ++i) {
        const auto &influences = weights[i];
        Mat transform{};
        float best = 0;
        int strongest = 0;
        for (int j = 0; j < 4; ++j) {
            float w = detail::checked(influences.weights[j]);
            if (w == 0) continue;
            if (w < 0) throw std::invalid_argument("Negative skin weight");
            int bone = influences.joints[j];
            transform = simd_linear_combination(1, transform, w, palette.at(bone));
            if (w > best) {
                best = w;
                strongest = bone;
            }
        }
        float total = detail::checked(transform.columns[3].w);
        if (total <= 0) throw std::invalid_argument("Unweighted vertex");
        for (auto &col : transform.columns) col /= total;
        Vertex v = bind[i];
        v.position = point(transform, v.position);

        // The blended matrix can shear even when its inputs only rotate. Use
        // inverse transpose, falling back to the strongest bone at a collapse.
        simd_float3x3 linear{transform.columns[0].xyz, transform.columns[1].xyz,
                             transform.columns[2].xyz};
        F3 n = v.normal.f().xyz;
        if (fabsf(simd_determinant(linear)) > 1.e-10f)
            n = simd_mul(simd_transpose(simd_inverse(linear)), n);
        else
            n = simd_mul(palette[strongest], v.normal.f()).xyz;
        v.normal = norm(V(n));
        output[i] = v;
    }
}
} // namespace StageKit::Animation
