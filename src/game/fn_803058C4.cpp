#include "port/types.h"
#include "math/vec.h"
struct Emitter { F32 rMin, rMax; U8 rings; char p9[0xf]; virtual Vec3f* Pos(); };
struct Ring {
    GP(GP(Emitter)) a; S32 n;
    GP(Emitter)& operator[](int k) { return a[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(Emitter)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Owner { char p0[0x144]; GP(Ring) emitters; };
struct M4 { F32 m[4][4]; };
static inline Vec3f Transform(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
struct Patch {
    char p0[0x40];
    GP(Owner) owner;
    char p44[8];
    M4 toLocal;
    char p8c[0x9c];
    Vec3f scale;
};
extern "C" int fn_8030562C(Patch* t, int node, float cx, float cz, float half, int depth, float x0, float z0, float x1, float z1);
static inline int Stamp(Patch* t, int k, const Vec3f& p, float r)
{
    float hx = r * t->scale.x;
    float hz = r * t->scale.z;
    return fn_8030562C(t, 0, 0.5f, 0.5f, 0.5f, k, p.x - hx, p.z - hz, p.x + hx, p.z + hz);
}
// Stamps every ring of every emitter (walked from the last) into the patch's quadtree, the ring index as depth.
// Stops when a stamp returns over 0x100.
extern "C" void fn_803058C4(Patch* t)
{
    int n = t->owner->emitters->n;
    if (n == 0) return;
    for (int i = n - 1; i >= 0; i--) {
        Emitter* e = t->owner->emitters->At(i);
        if (e->rings == 0) continue;
        float r = e->rMax;
        float dr = 0.0f;
        if (e->rings > 1) dr = (r - e->rMin) / (float)(e->rings - 1);
        Vec3f p = *e->Pos();
        p = Transform(p, t->toLocal);
        for (int k = 0; k < e->rings; k++) {
            if (Stamp(t, k, p, r) > 0x100) return;
            r -= dr;
        }
    }
}
