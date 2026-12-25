#include "port/types.h"
// Local copy of the math/vec.h types with the by-value getters and the setters that this function uses.
struct Mtx33 { F32 m[9]; };
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    void SetX(float v) { x = v; }
    void SetY(float v) { y = v; }
    void SetZ(float v) { z = v; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(x - o.x, y - o.y, z - o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*(const Mtx33& M) const {
        return Vec3f(x * M.m[0] + y * M.m[3] + z * M.m[6],
                     x * M.m[1] + y * M.m[4] + z * M.m[7],
                     x * M.m[2] + y * M.m[5] + z * M.m[8]);
    }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
};

// Cloth triangle `tri` against an oriented box widened by the triangle's margin: separating-axis test on the 3 box faces, the
// triangle normal and the 9 edge x box-axis products. When all overlap, the vertices are pushed out: along the cloth normal when
// `alongNormal` is set, otherwise along the axis of least penetration.
struct Tri { U16 v[3]; };
struct Topo { char pad0[0xc]; GP(Tri) tris; };
struct Vert { S32 pad0; Vec3f pos; char pad10[0x14]; };
struct Sim { char pad0[0x40]; Vec3f normal; };
struct Cloth { S32 pad0; GP(Topo) topo; S32 pad8; GP(Vert) verts; char pad10[0x10]; GP(F32) margin; char pad24[0x20]; GP(Sim) sim;
    Vec3f& Pos(int i) { return verts[i].pos; }
};
struct Box { char pad0[0x10]; Vec3f ext; S32 pad1c; GP(Mtx33) rot; GP(Vec3f) pos; };

static inline Vec3f ToLocal(const Mtx33& M, const Vec3f& v) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline void Local(Vec3f& r, const Box* b, const Vec3f& p) { r = ToLocal(*b->rot, p - *b->pos); }
static inline Vec3f operator+(const Vec3f& v, float s) { return Vec3f(v.x + s, v.y + s, v.z + s); }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Grow(Vec3f& v, float s) { v = v + s; return v; }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b) {
    Vec3f t;
    Vec3f& q = t;
    q.Set(a.Y() * b.Z() - b.Y() * a.Z(), -(a.X() * b.Z() - b.X() * a.Z()), a.X() * b.Y() - b.X() * a.Y());
    r = t;
}
static inline void Negate(Vec3f& v) { v = -v; }
static inline int SepMin(float a, float b, float c, float r, F32& d) {
    if (b < a) {
        if (c < b) { if (c >= r) return 1; d = r - c; return 0; }
        if (b >= r) return 1;
        d = r - b;
        return 0;
    }
    if (c < a) { if (c >= r) return 1; d = r - c; return 0; }
    if (a >= r) return 1;
    d = r - a;
    return 0;
}
static inline int SepMax(float a, float b, float c, float r, F32& d) {
    if (b > a) {
        if (c > b) { if (c <= -r) return 1; d = r + c; return 0; }
        if (b <= -r) return 1;
        d = r + b;
        return 0;
    }
    if (c > a) { if (c <= -r) return 1; d = r + c; return 0; }
    if (a <= -r) return 1;
    d = r + a;
    return 0;
}
static inline int SepEdge(float b, float r, float a, F32& d0, F32& d1) {
    if (b < a) {
        d0 = r - b;
        if (d0 <= 0.0f) return 1;
        d1 = a + r;
        if (d1 <= 0.0f) return 1;
    } else {
        d0 = r - a;
        if (d0 <= 0.0f) return 1;
        d1 = b + r;
        if (d1 <= 0.0f) return 1;
    }
    return 0;
}
static inline void World(Vec3f& r, const Box* b, const Vec3f& v) { r = v * *b->rot + *b->pos; }
static inline void Corner(Vec3f& c, const Box* b, const Vec3f& e, const Vec3f& n) {
    Vec3f u = ToLocal(*b->rot, n);
    c = e;
    if (u.x < 0.0f) c.x = -c.x;
    if (u.y < 0.0f) c.y = -c.y;
    if (u.z < 0.0f) c.z = -c.z;
    c = c * *b->rot + *b->pos;
}
static inline void Above(Vec3f& p, const Vec3f& c, Cloth* o) {
    float d = Dot(o->sim->normal, (c - p).Ref());
    if (d > 0.0f) p += o->sim->normal * d;
}
#define PUSH_MIN(m, r) { p0 = v0.m(); p1 = v1.m(); p2 = v2.m(); float k = r; if (p0 < k) p0 = k; if (p1 < k) p1 = k; if (p2 < k) p2 = k; v0.Set##m(p0); v1.Set##m(p1); v2.Set##m(p2); }
#define PUSH_MAX(m, r) { p0 = v0.m(); p1 = v1.m(); p2 = v2.m(); float k = r; if (p0 > k) p0 = k; if (p1 > k) p1 = k; if (p2 > k) p2 = k; v0.Set##m(p0); v1.Set##m(p1); v2.Set##m(p2); }
static inline void PushEdge(float& a1, float& a2, float& b1, float& b2, float& c1, float& c2,
                            float pa, float pb, float r, float w, float e1, float e2) {
    if (pa < r) {
        float t = (r - pa) * w;
        float u = t * e2;
        b1 -= u; c1 -= u;
        u = t * e1;
        b2 += u; c2 += u;
    }
    if (pb < r) {
        float t = (r - pb) * w;
        float u = t * e2;
        a1 -= u;
        a2 += t * e1;
    }
}
#define PUSH_EDGE(m1, m2, m3, s) { \
    p0 = vp[k]->m1(); p1 = vp[k]->m2(); p2 = vp[k + 1]->m1(); p3 = vp[k + 1]->m2(); p4 = vp[k + 2]->m1(); p5 = vp[k + 2]->m2(); \
    PushEdge(p0, p1, p2, p3, p4, p5, s pa[k].m3(), s pb[k].m3(), rad[k].m3(), inv[k].m3(), s ed[k].m1(), s ed[k].m2()); \
    vp[k]->Set##m1(p0); vp[k]->Set##m2(p1); vp[k + 1]->Set##m1(p2); vp[k + 1]->Set##m2(p3); vp[k + 2]->Set##m1(p4); vp[k + 2]->Set##m2(p5); }

extern "C" void fn_8027CBAC(Cloth* o, Box* box, int tri, int alongNormal)
{
    int i0 = o->topo->tris[tri].v[0], i1 = o->topo->tris[tri].v[1], i2 = o->topo->tris[tri].v[2];
    Vec3f v0, v1, v2;
    Local(v0, box, o->Pos(i0));
    Local(v1, box, o->Pos(i1));
    Local(v2, box, o->Pos(i2));
    Vec3f e = box->ext;
    Grow(e, o->margin[tri]);
    F32 d[25];
    if (SepMin(v0.X(), v1.X(), v2.X(), e.X(), d[0])) return;
    if (SepMax(v0.X(), v1.X(), v2.X(), e.X(), d[1])) return;
    if (SepMin(v0.Y(), v1.Y(), v2.Y(), e.Y(), d[2])) return;
    if (SepMax(v0.Y(), v1.Y(), v2.Y(), e.Y(), d[3])) return;
    if (SepMin(v0.Z(), v1.Z(), v2.Z(), e.Z(), d[4])) return;
    if (SepMax(v0.Z(), v1.Z(), v2.Z(), e.Z(), d[5])) return;
    Vec3f ed[3];
    ed[0] = v2 - v1;
    ed[1] = v0 - v2;
    Vec3f n;
    SetCross(n, ed[0], ed[1]);
    float dist = Dot(v0, n);
    if (dist < 0.0f) { Negate(n); dist = -dist; }
    Vec3f an = Abs(n);
    d[6] = (e * an).Sum() - dist;
    if (d[6] <= 0.0f) return;
    Vec3f* vp[5] = { &v0, &v1, &v2, &v0, &v1 };
    ed[2] = v1 - v0;
    Vec3f ab[3];
    int i;
    for (i = 0; i < 3; i++) ab[i] = Abs(ed[i]);
    Vec3f rad[3], pa[3], pb[3];
    int k = 7;
    for (i = 0; i < 3; i++) {
        rad[i].SetX(ab[i].Y() * e.Z() + ab[i].Z() * e.Y());
        pa[i].SetX(ed[i].Y() * vp[i + 1]->Z() - ed[i].Z() * vp[i + 1]->Y());
        pb[i].SetX(ed[i].Y() * vp[i]->Z() - ed[i].Z() * vp[i]->Y());
        if (SepEdge(pb[i].X(), rad[i].X(), pa[i].X(), d[k], d[k + 1])) return;
        k += 2;
        rad[i].SetY(ab[i].Z() * e.X() + ab[i].X() * e.Z());
        pa[i].SetY(ed[i].Z() * vp[i + 1]->X() - ed[i].X() * vp[i + 1]->Z());
        pb[i].SetY(ed[i].Z() * vp[i]->X() - ed[i].X() * vp[i]->Z());
        if (SepEdge(pb[i].Y(), rad[i].Y(), pa[i].Y(), d[k], d[k + 1])) return;
        k += 2;
        rad[i].SetZ(ab[i].X() * e.Y() + ab[i].Y() * e.X());
        pa[i].SetZ(ed[i].X() * vp[i + 1]->Y() - ed[i].Y() * vp[i + 1]->X());
        pb[i].SetZ(ed[i].X() * vp[i]->Y() - ed[i].Y() * vp[i]->X());
        if (SepEdge(pb[i].Z(), rad[i].Z(), pa[i].Z(), d[k], d[k + 1])) return;
        k += 2;
    }
    if (alongNormal) {
        Vec3f c;
        Corner(c, box, e, o->sim->normal);
        Above(o->Pos(i0), c, o);
        Above(o->Pos(i1), c, o);
        Above(o->Pos(i2), c, o);
        return;
    }
    Vec3f s;
    int best = 0;
    for (i = 1; i < 6; i++)
        if (d[i] < d[best]) best = i;
    float low = d[best] * d[best];
    float dn = d[6];
    d[6] = dn / Dot(n, n);
    dn *= d[6];
    if (dn < low) { low = dn; best = 6; }
    Vec3f inv[3];
    k = 6;
    for (i = 0; i < 3; i++) {
        s = ed[i] * ed[i];
        inv[i].Set(1.0f / (s.y + s.z), 1.0f / (s.x + s.z), 1.0f / (s.x + s.y));
        float t;
        k++; t = d[k] * d[k] * inv[i].X(); if (t < low) { low = t; best = k; }
        k++; t = d[k] * d[k] * inv[i].X(); if (t < low) { low = t; best = k; }
        k++; t = d[k] * d[k] * inv[i].Y(); if (t < low) { low = t; best = k; }
        k++; t = d[k] * d[k] * inv[i].Y(); if (t < low) { low = t; best = k; }
        k++; t = d[k] * d[k] * inv[i].Z(); if (t < low) { low = t; best = k; }
        k++; t = d[k] * d[k] * inv[i].Z(); if (t < low) { low = t; best = k; }
    }
    float p0, p1, p2, p3, p4, p5;
    switch (best) {
    case 0: PUSH_MIN(X, e.X()) break;
    case 1: PUSH_MAX(X, -e.X()) break;
    case 2: PUSH_MIN(Y, e.Y()) break;
    case 3: PUSH_MAX(Y, -e.Y()) break;
    case 4: PUSH_MIN(Z, e.Z()) break;
    case 5: PUSH_MAX(Z, -e.Z()) break;
    case 6:
        n *= d[6];
        v0 += n;
        v1 += n;
        v2 += n;
        break;
    default:
        i = best - 7;
        k = i / 6;
        switch (i % 6) {
        case 0: PUSH_EDGE(Y, Z, X, ) break;
        case 1: PUSH_EDGE(Y, Z, X, -) break;
        case 2: PUSH_EDGE(Z, X, Y, ) break;
        case 3: PUSH_EDGE(Z, X, Y, -) break;
        case 4: PUSH_EDGE(X, Y, Z, ) break;
        default: PUSH_EDGE(X, Y, Z, -) break;
        }
    }
    World(o->Pos(i0), box, v0);
    World(o->Pos(i1), box, v1);
    World(o->Pos(i2), box, v2);
}
