#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees to radians
float fn_8018D25C(float);                // cosf
float fn_8018D424(float);                // sinf
}
struct Vtx { F32 x, y, u, v, r, g, b, a; };
struct Quad { S32 f0; Vtx v[4]; char p84[0x18]; };
struct Arc { char pad[4]; F32 outer, inner; char padc[4]; F32 start; };
struct M33 {
    F32 m[9];
    M33() {}
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
static inline float X(const Vec2f& v) { return v.x; }
static inline float Y(const Vec2f& v) { return v.y; }
inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6], v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
static inline float Rad(float d) { return d * lbl_80406F88; }
static inline void SetY(Vec2f& v, float y) { v.y = y; }
static inline void Set2(Vec2f& v, float x, float y) { v.x = x; v.y = y; }
// Quads along an arc round (middle of x0..x1, y1): 3 degrees wide, one every 3.2 degrees. +0x04 outer and inner radius.
extern "C" void fn_802D8E8C(Arc* o, float x0, float x1, float y0, float y1, int n, Quad* q)
{
    Vec3f v(0.0f, 0.0f, 0.0f);
    v.Set(-1.0f, 0.0f, 0.0f);
    Vec2f c;
    SetY(c, 0.0f);
    c.x = (x1 - x0) * 0.5f + x0;
    SetY(c, y1);
    for (int i = 0; i < n; i++) {
        float a = (float)i * 3.2f;
        Vec3f d;
        M33 m;
        m.SetRotZ(Rad(o->start + a));
        d = v * m;
        Vec2f p, r;
        Set2(p, o->inner * d.x + X(c), o->inner * d.y + Y(c));
        Set2(r, o->outer * d.x + X(c), o->outer * d.y + Y(c));
        q[i].v[0].x = p.x;
        q[i].v[0].y = p.y;
        q[i].v[3].x = r.x;
        q[i].v[3].y = r.y;
        a += 3.0f;
        m.SetRotZ(Rad(o->start + a));
        d = v * m;
        Set2(p, o->inner * d.x + X(c), o->inner * d.y + Y(c));
        Set2(r, o->outer * d.x + X(c), o->outer * d.y + Y(c));
        q[i].v[1].x = p.x;
        q[i].v[1].y = p.y;
        q[i].v[2].x = r.x;
        q[i].v[2].y = r.y;
    }
}
