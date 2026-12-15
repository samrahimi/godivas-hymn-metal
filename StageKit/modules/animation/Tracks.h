#pragma once

#include "../../Vector.h"
#include <initializer_list>
#include <stdexcept>

namespace StageKit::Animation {
using Quat = simd_quatf;

enum class Interpolation { Step, Linear, Smooth };
enum class Wrap { Clamp, Loop, PingPong };

namespace detail {
inline float checked(float x) {
    if (!std::isfinite(x)) throw std::invalid_argument("Animation value must be finite");
    return x;
}
inline V checked(V v) {
    return {checked(v.x), checked(v.y), checked(v.z)};
}
inline Quat checked(Quat q) {
    if (checked(simd_dot(q, q)) < 1.e-16f) throw std::invalid_argument("Zero quaternion");
    return simd_normalize(q);
}
inline float interpolate(float a, float b, float t) { return mix(a, b, t); }
inline V interpolate(V a, V b, float t) { return mix(a, b, t); }
inline Quat interpolate(Quat a, Quat b, float t) { return simd_slerp(a, b, t); }

// A shared time calculation lets a clip loop tracks of different lengths together.
inline float wrapTime(float t, float start, float end, Wrap wrap) {
    checked(t);
    if (wrap == Wrap::Clamp || start == end) return clamp(t, start, end);
    double span = double(end) - start;
    double period = wrap == Wrap::Loop ? span : 2 * span;
    double f = std::fmod(double(t) - start, period);
    if (f < 0) f += period;
    return float(start + (f > span ? period - f : f));
}
} // namespace detail

inline Quat axisAngle(V axis, float radians) {
    float length = detail::checked(len(axis));
    if (length < 1.e-8f) throw std::invalid_argument("Zero rotation axis");
    return simd_quaternion(detail::checked(radians), (axis / length).f().xyz);
}

template <class T> struct Key {
    float time; // Seconds
    T value;
    Interpolation interpolation = Interpolation::Linear; // Outgoing interval
};

// Seek in either direction. No mutable playback cursor or per-sample allocations.
template <class T> class Track {
    vector<Key<T>> keys;

  public:
    Track() = default;
    Track(std::initializer_list<Key<T>> list) {
        keys.reserve(list.size());
        for (auto key : list) set(key);
    }
    bool empty() const { return keys.empty(); }
    void set(Key<T> key) {
        detail::checked(key.time);
        key.value = detail::checked(key.value);
        auto at = std::lower_bound(keys.begin(), keys.end(), key.time,
                                   [](const Key<T> &a, float t) { return a.time < t; });
        if (at != keys.end() && at->time == key.time)
            *at = key;
        else
            keys.insert(at, key);
    }
    T sample(float time, Wrap wrap = Wrap::Clamp) const {
        if (empty()) throw std::logic_error("Cannot sample an empty track");
        float t = detail::wrapTime(time, keys.front().time, keys.back().time, wrap);
        if (t >= keys.back().time) return keys.back().value;
        auto next = std::upper_bound(keys.begin(), keys.end(), t,
                                     [](float x, const Key<T> &a) { return x < a.time; });
        const auto &prev = next[-1];
        if (prev.interpolation == Interpolation::Step) return prev.value;
        float f = float((double(t) - prev.time) / (double(next->time) - prev.time));
        if (prev.interpolation == Interpolation::Smooth) f = smooth(0, 1, f);
        return detail::interpolate(prev.value, next->value, f);
    }
};
} // namespace StageKit::Animation
