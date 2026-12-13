#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <simd/simd.h>
#include <string>
#include <vector>

namespace StageKit {
using std::max, std::min, std::clamp, std::string, std::vector;
constexpr float PI = 3.14159265f, TAU = 6.2831853f;
using F4 = simd_float4;
using F3 = simd_float3;
using Mat = simd_float4x4;
struct V {
    float x, y, z;
    constexpr V(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
    explicit V(F3 a) : x(a.x), y(a.y), z(a.z) {}
    V operator+(V q) const { return V(x + q.x, y + q.y, z + q.z); }
    V operator-(V q) const { return V(x - q.x, y - q.y, z - q.z); }
    V operator-() const { return V(-x, -y, -z); }
    V operator*(float q) const { return V(x * q, y * q, z * q); }
    V operator/(float q) const { return *this * (1 / q); }
    V &operator+=(V q) { return *this = *this + q; }
    V &operator-=(V q) { return *this = *this - q; }
    F4 f(float w = 0) const { return F4{x, y, z, w}; }
};
inline V operator*(float f, V v) {
    return v * f;
}
inline float dot(V a, V b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline V cross(V a, V b) {
    return V(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline float len(V v) {
    return sqrtf(dot(v, v));
}
inline V norm(V v) {
    return v / max(1.e-8f, len(v));
}
inline float sat(float v) {
    return clamp(v, 0.f, 1.f);
}
inline float smooth(float a, float b, float x) {
    float f = sat((x - a) / (b - a));
    return f * f * (3 - 2 * f);
}
inline float mix(float a, float b, float f) {
    return a + f * (b - a);
}
inline V mix(V a, V b, float f) {
    return a + (b - a) * f;
}
inline float fract(float f) {
    return f - floorf(f);
}
inline float rand1(int i) {
    uint32_t n = uint32_t(i) * 747796405u + 2891336453u;
    n = ((n >> ((n >> 28u) + 4u)) ^ n) * 277803737u;
    return float((n >> 22) ^ n) * (1.f / 4294967296.f);
}
inline V rgb(unsigned color) {
    static const auto table = []() {
        std::array<float, 256> values;
        for (int i = 0; i < 256; i++) values[i] = powf(i / 255.f, 2.2f);
        return values;
    }();
    return V(table[(color >> 16) & 255], table[(color >> 8) & 255], table[color & 255]);
}
} // namespace StageKit
