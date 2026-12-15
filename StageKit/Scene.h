#pragma once
#include "Atlas.h"
#include "Vector.h"
#include <cstdio>
#include <cstdlib>
namespace StageKit {
// Immediate-mode draw list. Build and submit a single scene at a time.
// Both hosts reset the list before handing control to the application.
struct M {
    V col;
    float metal, rough, glow;
    M(unsigned c = 0xFFFFFF, float m = .25, float r = .30, float g = 0)
        : col(rgb(c)), metal(m), rough(r), glow(g) {}
    M(V c, float m, float r, float g = 0) : col(c), metal(m), rough(r), glow(g) {}
};
struct Xform {
    F4 x, y, z, p;
    F4 vec(V v) const { return x * v.x + y * v.y + z * v.z; }
    F4 pt(V v) const { return p + vec(v); }
};
inline Xform cur;
inline Xform stack_[256];
inline int nstack = 0;
inline void push() {
    if (nstack == 256) {
        std::fputs("StageKit transform stack overflow\n", stderr);
        std::abort();
    }
    stack_[nstack++] = cur;
}
inline void pop() {
    if (!nstack) {
        std::fputs("StageKit transform stack underflow\n", stderr);
        std::abort();
    }
    cur = stack_[--nstack];
}
inline void move(V v) {
    cur.p = cur.pt(v);
}
inline void move(float x, float y, float z) {
    move(V(x, y, z));
}
inline void scale(float x, float y, float z) {
    cur.x *= x;
    cur.y *= y;
    cur.z *= z;
}
inline void scale(float v) {
    scale(v, v, v);
}
inline void rotaxes(F4 &a, F4 &b, float angle) {
    float c = cosf(angle), s = sinf(angle);
    F4 q = c * a + s * b;
    b = c * b - s * a;
    a = q;
}
inline void rx(float a) {
    rotaxes(cur.y, cur.z, a);
}
inline void ry(float a) {
    rotaxes(cur.z, cur.x, a);
}
inline void rz(float a) {
    rotaxes(cur.x, cur.y, a);
}
struct Instance {
    Xform m;
    F4 paint, params;
};
enum Shapes {
    Cube,
    Soft,
    SoftLo,
    Sphere,
    SphereLo,
    SphereMini,
    Cyl,
    CylLo,
    CylMini,
    Donut,
    DonutLo,
    TextShape,
    Count
};
inline vector<Instance> inst[Count];
inline float t, b, kick, snare, energy, voice;
struct Cam {
    V pos = {0, 3, 10}, look = {0, 2, 0};
    float fov = 37, roll = 0, dof = .45, exposure = 1, glow = .12, haze = .048, flare = .15;
    V sun = {-.50, .72, .62}, sunColor = {2.25, 1.86, 1.54}, fill = {.24, .47, .84},
      rim = {1.50, .28, .15};
    V sky = {.008, .016, .048}, fog = {.055, .086, .18};
    float flash = 0, fade = 1, stars = 0, focus = 0;
};
inline Cam cam;
inline void camera(V eye, V aim, float fov = 37, float roll = 0) {
    cam.pos = eye;
    cam.look = aim;
    cam.fov = fov;
    cam.roll = roll;
}
struct Beam {
    F4 source, axis, color;
};
inline Beam beams[20];
inline int nBeam = 0;
inline void beam(V a, V d, float r, unsigned c, float l) {
    if (nBeam < 20) beams[nBeam++] = {cur.pt(a), norm(V(cur.vec(d).xyz)).f(r), (rgb(c) * l).f()};
}
inline void put(Shapes id, Xform m, M mat, float u = 0, float v = 0) {
    inst[id].push_back({m, mat.col.f(mat.glow), F4{mat.metal, mat.rough, u, v}});
}
inline float unitScale() {
    return simd_length(cur.x.xyz);
}
inline float angular(F4 p, float r) {
    return fabsf(r) * unitScale() / max(.08f, simd_length(p.xyz - cam.pos.f().xyz));
}
inline void box(V a, V size, M m, float bevel = 0) {
    V d = size * .5;
    float r = min(bevel, min({d.x, d.y, d.z}));
    F4 p = cur.pt(a);
    if (r < .0001f) {
        put(Cube, {cur.x * d.x, cur.y * d.y, cur.z * d.z, p}, m);
        return;
    }
    Xform xf = {cur.x, cur.y, cur.z, p};
    xf.x.w = d.x - r;
    xf.y.w = d.y - r;
    xf.z.w = d.z - r;
    put(angular(p, r) > .006 ? Soft : SoftLo, xf, m, r);
}
inline void ball(V a, V r, M m) {
    F4 p = cur.pt(a);
    float k = angular(p, max({r.x, r.y, r.z}));
    put(k > .038 ? Sphere : (k > .007 ? SphereLo : SphereMini),
        {cur.x * r.x, cur.y * r.y, cur.z * r.z, p}, m);
}
inline void ball(V a, float r, M m) {
    ball(a, V(r, r, r), m);
}
inline void cone(V a, V end, float R, float r, M m) {
    V z = end - a;
    if (dot(z, z) < 1.e-12) return;
    V x = norm(cross(fabsf(z.y) > .85f * len(z) ? V(1, 0, 0) : V(0, 1, 0), z)), y = norm(cross(z, x));
    F4 p = cur.pt((a + end) * .5);
    float k = angular(p, max(R, r));
    Xform mtx = {cur.vec(x), cur.vec(y), cur.vec(z), p};
    mtx.z.w = len(z);
    put(k > .03 ? Cyl : (k > .006 ? CylLo : CylMini), mtx, m, R, r);
}
inline void rod(V a, V e, float r, M m) {
    cone(a, e, r, r, m);
}
inline void tube(V a, V e, float r, M m) {
    rod(a, e, r, m);
    ball(a, r, m);
    ball(e, r, m);
}
inline void ring(V c, float r, float s, M m) {
    F4 p = cur.pt(c);
    put(angular(p, r) > .052 ? Donut : DonutLo, {cur.x, cur.y, cur.z, p}, m, r, s);
}
struct Letter {
    float x, y, w, h, advance, cap;
};
inline std::array<Typeface, fontCount> styles;
inline Letter letters[fontCount * 96];
inline void label(const string &str, V c, float w, float h, M m, int font = 0) {
    if (font < 0 || font >= fontCount) font = 0;
    const auto &style = styles[font];
    auto idx = [&](unsigned char v) { return max(0, min(95, v - 32)) + 96 * font; };
    if (str.empty()) return;
    float xmax = 0, xmin = letters[idx(str.front())].x;
    for (char ch : str) xmax += letters[idx(ch)].advance;
    Letter &last = letters[idx(str.back())];
    xmax += last.x + last.w - last.advance;
    float dx = w / max(.1f, xmax - xmin), dy = h / max(1.f, last.cap);
    // Keep each face near its natural proportions, centering within the plate.
    if (str.size() > 1 && !style.stretch) {
        dx = min(dx, dy * style.widthLimit);
        dy = min(dy, dx * style.heightLimit);
    }
    float x = c.x - dx * (xmax + xmin) * .5f;
    for (char ch : str) {
        int i = idx(ch);
        Letter l = letters[i];
        if (ch != ' ') {
            F4 p = cur.pt(
                V(x + (l.x + l.w * .5) * dx, c.y + (l.y + l.h * .5f) * dy - .5f * dy * l.cap, c.z));
            Xform tr = {cur.x * (l.w + 8) * .5f * dx, cur.y * (l.h + 8) * .5f * dy, cur.z, p};
            tr.x.w = (l.w + 8) / cell;
            tr.y.w = (l.h + 8) / cell;
            put(TextShape, tr, m, i % 24, i / 24);
        }
        x += l.advance * dx;
    }
}
struct Uniforms {
    Mat vp, light, inv;
    F4 eye, forward, lightDir, sunColor, fill, rim, sky, fog, time, post, lens;
    Beam lights[20];
};
inline Mat view(V origin, V f, float roll) {
    // For a camera directly above the stage, use -Z as the screen's up direction.
    V z = len(f) < 1.e-8f ? V(0, 0, -1) : norm(f);
    V up = fabsf(z.y) > .999999f ? V(0, 0, z.y > 0 ? 1 : -1) : V(0, 1, 0);
    V x = norm(cross(z, up)), y = cross(x, z);
    V r = x * cosf(roll) + y * sinf(roll), u = y * cosf(roll) - x * sinf(roll);
    return simd_transpose(
        Mat{r.f(-dot(origin, r)), u.f(-dot(origin, u)), z.f(-dot(origin, z)), F4{0, 0, 0, 1}});
}
inline Uniforms uniforms() {
    Uniforms u = {};
    float q = 1.f / tanf(cam.fov * PI / 360);
    float near = .055, far = 220;
    Mat proj = {F4{q * 9 / 16, 0, 0, 0}, F4{0, q, 0, 0}, F4{0, 0, far / (far - near), 1},
                F4{0, 0, -near * far / (far - near), 0}};
    u.vp = simd_mul(proj, view(cam.pos, cam.look - cam.pos, cam.roll));
    u.inv = simd_inverse(u.vp);
    float focus = cam.focus > 0 ? cam.focus : len(cam.pos - cam.look);
    float radius = max(5.2f, min(45.f, focus * 2.15f / q + 1.5f));
    float ortho = 1 / radius;
    Mat shadowProj = {F4{ortho, 0, 0, 0}, F4{0, ortho, 0, 0}, F4{0, 0, .01, 0}, F4{0, 0, .5, 1}};
    u.light = simd_mul(shadowProj, view(cam.look, -cam.sun, 0));
    u.eye = cam.pos.f(focus);
    u.forward = norm(cam.look - cam.pos).f(q);
    u.lightDir = norm(cam.sun).f(radius);
    u.sunColor = cam.sunColor.f(cam.exposure);
    u.fill = cam.fill.f(cam.dof);
    u.rim = cam.rim.f(cam.glow);
    u.sky = cam.sky.f(cam.stars);
    u.fog = cam.fog.f(cam.haze);
    u.time = F4{t, b, kick, float(nBeam)};
    u.post = F4{cam.flash, cam.fade, cam.flare, energy};
    u.lens = F4{near, far, 0, 0};
    std::copy(beams, beams + nBeam, u.lights);
    return u;
}
namespace detail {
// A module with an extra draw list can join the same scene lifecycle.
inline void (*clearGeometry)() = nullptr;
}
inline void reset(float seconds = 0) {
    if (detail::clearGeometry) detail::clearGeometry();
    for (auto &v : inst) v.clear();
    nBeam = nstack = 0;
    cur = {F4{1, 0, 0, 0}, F4{0, 1, 0, 0}, F4{0, 0, 1, 0}, F4{0, 0, 0, 1}};
    cam = Cam();
    t = seconds;
    b = kick = snare = energy = voice = 0;
}
} // namespace StageKit
