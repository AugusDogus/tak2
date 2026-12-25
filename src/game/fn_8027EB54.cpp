#include "port/types.h"
struct Mtx33 { F32 m[9]; };
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator+(float k) const { return Vec3f(x + k, y + k, z + k); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(x - o.x, y - o.y, z - o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*(const Mtx33& M) const {
        return Vec3f(x * M.m[0] + y * M.m[3] + z * M.m[6],
                     x * M.m[1] + y * M.m[4] + z * M.m[7],
                     x * M.m[2] + y * M.m[5] + z * M.m[8]);
    }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    Vec3f operator+=(float k) { Vec3f t = *this + k; *this = t; return t; }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
};
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline Vec3f operator*(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Edge { U16 a, b; };
struct Mesh { char pad0[0x10]; GP(Edge) links; };
struct Particle { S32 pad0; Vec3f pos; char pad10[0xc]; F32 radius; char pad20[4]; };
struct Body { char pad0[0x40]; Vec3f up; };
struct Cloth {
    char pad0[4];
    GP(Mesh) mesh;
    char pad8[4];
    GP(Particle) parts;
    char pad10[0x14];
    GP(F32) linkRadius;
    char pad28[0x1c];
    GP(Body) body;
    Vec3f& Pos(int i) { return parts[i].pos; }
};
struct BoxShape {
    char pad0[0x10];
    Vec3f half;
    char pad1c[4];
    GP(Mtx33) rot;
    GP(Vec3f) center;
    void ToLocal(Vec3f& r, const Vec3f& v) const { r = *rot * (v - *center); }
    void ToWorld(Vec3f& r, const Vec3f& v) const { r = v * *rot + *center; }
};
// The corner of a box with half extents h that lies furthest along dir, in world space.
static inline void Corner(Vec3f& far, BoxShape* b, const Vec3f& h, const Vec3f& dir)
{
    Vec3f d = *b->rot * dir;
    far = h;
    if (!(d.x >= 0.0f)) far.x = -far.x;
    if (!(d.y >= 0.0f)) far.y = -far.y;
    if (!(d.z >= 0.0f)) far.z = -far.z;
    b->ToWorld(far, far);
}
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
// Clamps both ends to the face on the side the segment's middle is on.
static inline void Clip(float& a, float& b, float lim, float side)
{
    if (side >= 0.0f) {
        if (a < lim) a = lim;
        if (b < lim) b = lim;
    } else {
        lim = -lim;
        if (a > lim) a = lim;
        if (b > lim) b = lim;
    }
}
// Moves both ends across the segment, in the plane of two axes.
static inline void Slide(float& a0, float& b0, float& a1, float& b1, float push, float ea, float eb, float side)
{
    float da, db;
    if (side >= 0.0f) {
        da = -push * eb;
        db = push * ea;
    } else {
        db = -push * ea;
        da = push * eb;
    }
    a0 += da;
    a1 += da;
    b0 += db;
    b1 += db;
}
// Pushes a cloth edge out of an oriented box: along the cloth's axis, or along the axis of least overlap.
extern "C" void fn_8027EB54(Cloth* o, BoxShape* b, int idx, int along)
{
    int i0 = o->mesh->links[idx].a;
    int i1 = o->mesh->links[idx].b;
    Vec3f p0, p1;
    b->ToLocal(p0, o->Pos(i0));
    b->ToLocal(p1, o->Pos(i1));
    Vec3f c((p0.x + p1.x) * 0.5f, (Y(p0) + p1.y) * 0.5f, (Z(p0) + p1.z) * 0.5f);
    Vec3f e = p1 - c;
    Vec3f h = b->half;
    h += o->linkRadius[idx];
    F32 dist[6];
    Vec3f ae = Abs(e);
    Vec3f ac = Abs(c);
    Vec3f n;
    dist[0] = h.x + ae.x - ac.x;
    if (dist[0] < 0.0f) return;
    dist[1] = h.y + ae.y - ac.y;
    if (dist[1] < 0.0f) return;
    dist[2] = h.z + ae.z - ac.z;
    if (dist[2] < 0.0f) return;
    n.x = c.z * e.y - c.y * e.z;
    float nx = __builtin_fabsf(n.x);
    dist[3] = h.y * ae.z + h.z * ae.y - nx;
    if (dist[3] < 0.0f) return;
    n.y = c.x * e.z - c.z * e.x;
    dist[4] = h.x * ae.z + h.z * ae.x - __builtin_fabsf(n.y);
    if (dist[4] < 0.0f) return;
    n.z = c.y * e.x - c.x * e.y;
    dist[5] = h.x * ae.y + h.y * ae.x - __builtin_fabsf(n.z);
    if (dist[5] < 0.0f) return;
    if (along) {
        Vec3f far;
        Corner(far, b, h, o->body->up);
        float t = Dot(o->body->up, (far - o->Pos(i0)).Ref());
        if (t > 0.0f)
            o->Pos(i0) += o->body->up * t;
        t = Dot(o->body->up, (far - o->Pos(i1)).Ref());
        if (t > 0.0f)
            o->Pos(i1) += o->body->up * t;
    } else {
        F32 push[3];
        int axis;
        if (dist[0] < dist[1])
            axis = dist[0] < dist[2] ? 0 : 2;
        else
            axis = dist[1] < dist[2] ? 1 : 2;
        float least = dist[axis] * dist[axis];
        push[0] = dist[3] / (e.y * e.y + e.z * e.z);
        float v = dist[3] * push[0];
        if (v < least) { least = v; axis = 3; }
        push[1] = dist[4] / (e.x * e.x + e.z * e.z);
        v = dist[4] * push[1];
        if (v < least) { least = v; axis = 4; }
        push[2] = dist[5] / (e.x * e.x + e.y * e.y);
        v = dist[5] * push[2];
        if (v < least) { least = v; axis = 5; }
        float a0, b0, a1, b1;
        switch (axis) {
        case 0:
            a0 = p0.x; b0 = p1.x;
            Clip(a0, b0, h.x, c.x);
            p0.x = a0; p1.x = b0;
            break;
        case 1:
            a0 = Y(p0); b0 = p1.y;
            Clip(a0, b0, h.y, c.y);
            SetY(p0, a0); p1.y = b0;
            break;
        case 2:
            a0 = Z(p0); b0 = p1.z;
            Clip(a0, b0, h.z, c.z);
            SetZ(p0, a0); p1.z = b0;
            break;
        case 3: {
            a0 = Y(p0); b0 = Z(p0); a1 = p1.y; b1 = p1.z;
            float q = push[0], ea = e.y, eb = e.z;
            Slide(a0, b0, a1, b1, q, ea, eb, n.x);
            SetY(p0, a0); SetZ(p0, b0); p1.y = a1; p1.z = b1;
            break;
        }
        case 4: {
            a0 = Z(p0); b0 = p0.x; a1 = p1.z; b1 = p1.x;
            float q = push[1], ea = e.z, eb = e.x;
            Slide(a0, b0, a1, b1, q, ea, eb, n.y);
            SetZ(p0, a0); p0.x = b0; p1.z = a1; p1.x = b1;
            break;
        }
        default: {
            a0 = p0.x; b0 = Y(p0); a1 = p1.x; b1 = p1.y;
            float q = push[2], ea = e.x, eb = e.y;
            Slide(a0, b0, a1, b1, q, ea, eb, n.z);
            p0.x = a0; SetY(p0, b0); p1.x = a1; p1.y = b1;
            break;
        }
        }
        b->ToWorld(o->Pos(i0), p0);
        b->ToWorld(o->Pos(i1), p1);
    }
}
