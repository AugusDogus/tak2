#include "math/plain_calls.h"
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct M4 {
    F32 m[4][4];
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Inst;
struct Sphere { S32 pad; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { VS3(a) virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc]; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (flags & 0x20) {
            bounder->Update(this);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
struct O {
    char p0[0x80];
    GP(Inst) inst;      // 0x80
    char p84[0x148 - 0x84];
    Vec3f hi;           // 0x148
    char p154[0x2c4 - 0x154];
    Vec3f scale;        // 0x2c4
    char p2d0[0x3a0 - 0x2d0];
    F32 radius;         // 0x3a0
};
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline float Max3f(float a, float b, float c) { return Max(a, Max(b, c)); }
static inline float Max3(const Vec3f& v) { return Max3f(v.x, v.y, v.z); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Updates the bounding sphere and box of the model instance.
extern "C" void fn_80207E18(O* o)
{
    float d = LenSq(o->hi);
    float r = o->radius * Max3(o->scale);
    o->inst->radius = sqrtf(Max(d, r * r));
    o->inst->Bounds();
}
