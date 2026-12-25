#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) { x = a; y = b; z = c; }
    V3 Set(float a, float b, float c) { x = a; y = b; z = c; return *this; }   // by value, like the other setters
    void Put(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Mtx44 {
    F32 m[16];
    void Transform(V3& d, const V3& v) const {
        d.Set(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
              v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
              v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
    }
};
struct Seg { V3 a, b; };
struct Rect {
#ifndef TAK2_HOST
    typedef int (Rect::*Cut)(const V3*, const V3*, V3*, V3*);
#define CUT_CALL(r, m, a, b, c, d) ((r)->*m)(a, b, c, d)
#else
    struct Cut {    // the same pointer to member as it lies in guest memory
        S16 delta, index;
        GFN(int, fn, (char*, const V3*, const V3*, V3*, V3*));
        bool operator!() const { return index == 0; }
    };
#define CUT_CALL(r, m, a, b, c, d) (m).fn((char*)(r) + (m).delta, a, b, c, d)
#endif
    F32 x0, z0, x1, z1;
    // Region of the point: 0 inside, +1 left, +2 right, +3 above, +6 below
    int Region(const V3& p) const
    {
        int r = 0;
        if (!(p.x <= x1)) r = 2;
        else if (!(p.x <= x0)) r = 1;
        if (!(p.z <= z1)) r += 6;
        else if (!(p.z <= z0)) r += 3;
        return r;
    }
    int Clip(const V3* a, const V3* b, V3* ca, V3* cb);
};
extern "C" Rect::Cut lbl_803A6C10[9][9];     // by the regions of the two end points
inline int Rect::Clip(const V3* a, const V3* b, V3* ca, V3* cb)
{
    int ra = Region(*a);
    int rb = Region(*b);
    Cut f = lbl_803A6C10[ra][rb];
    if (!f) return 0;
    if (ra < rb) return CUT_CALL(this, f, a, b, ca, cb);
    return CUT_CALL(this, f, b, a, cb, ca);
}
struct Def { char pad[0x10]; Mtx44 toWorld; };
struct Water {
    char pad[0x44];
    GP(Def) def;
    char pad48[0x135 - 0x48];
    U8 depth;
    char pad136[0x14c - 0x136];
    Rect rect;
};
extern "C" {
float fn_802FA9B4(Water*, float, float);                                          // height at (x, z)
void fn_802FAD08(const Seg*, const V3*, const V3*, const V3*, V3*, F32*);         // segment against triangle
}
static inline void Clamp(int& v, float n)
{
    if (v < 0) v = 0;
    else if ((float)v >= n) v = (int)(n - 1.0f);
}
// Puts p on the water surface at (x, z)
static inline void Sample(Water* o, V3& p, float x, float z) { p.Put(x, fn_802FA9B4(o, x, z), z); }
static inline void Swap(int& a, int& b) { int t = a; a = b; b = t; }
// Nearest hit of a segment (in the water's unit square) with the wave surface, sampled on the finest grid.
extern "C" int fn_802FB12C(Water* o, const Seg* seg, const V3* dir, V3* out)
{
    Seg in;
    if (!o->rect.Clip(&seg->a, &seg->b, &in.a, &in.b)) return 0;
    F32 best = 1.0f;
    float n = (float)(1 << (o->depth + 1));
    float cell = 1.0f / n;
    int x0 = (int)(seg->a.x * n);
    int z0 = (int)(seg->a.z * n);
    int x1 = (int)(seg->b.x * n);
    int z1 = (int)(seg->b.z * n);
    Clamp(x0, n);
    Clamp(z0, n);
    Clamp(x1, n);
    Clamp(z1, n);
    if (x0 > x1) Swap(x0, x1);
    if (z0 > z1) Swap(z0, z1);
    float half = cell * 0.5f;
    float z = (float)z0 * cell;
    for (int j = z0; j <= z1; j++) {
        V3 v[5];       // centre, near left, near right, far right, far left
        float zn = z + cell;
        float x = (float)x0 * cell;
        Sample(o, v[2], x, z);
        Sample(o, v[3], x, zn);
        for (int i = x0; i <= x1; i++) {
            Sample(o, v[0], x + half, z + half);
            float xn = x + cell;
            v[1] = v[2];
            Sample(o, v[2], xn, z);
            v[4] = v[3];
            Sample(o, v[3], xn, z + cell);
            x = xn;
            fn_802FAD08(seg, &v[0], &v[1], &v[2], out, &best);
            fn_802FAD08(seg, &v[0], &v[1], &v[4], out, &best);
            fn_802FAD08(seg, &v[0], &v[3], &v[4], out, &best);
            fn_802FAD08(seg, &v[0], &v[3], &v[2], out, &best);
        }
        z = zn;
    }
    if (best < 1.0f) {
        o->def->toWorld.Transform(*out, *out);
        return 1;
    }
    return 0;
}
