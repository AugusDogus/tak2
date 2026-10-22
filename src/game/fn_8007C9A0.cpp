#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_803D5280;        // game time
struct Rng { S32 a, b; };
extern Rng lbl_80405F88;          // random generator
float fn_801CDFCC(Rng*, float, float);    // random float in [a, b)
}
struct Proj { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void Settle(); virtual void w18(); virtual void w19(); virtual void Rest(); };

struct Rot { F32 m[9]; Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
static inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; r *= 1.0f / r.Length(); return r; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }

// Bounce off a surface object: reflect the reversed velocity about the surface's forward axis
// (+0x40 row 2) when it faces us, otherwise pop straight up by a random amount; set speed 10,
// attach to the surface (+0x28) and start the rest timer. The incoming normal is overwritten by
// the surface axis, and the away-direction computed in the else branch is discarded, as in the
// original (owns its literals).
extern "C" void fn_8007C9A0(char* o, int, Vec3f* n, char* hit)
{
    Vec3f d;
    Vec3f nrm = *n;
    d = Neg(F(Vec3f, o, 0x64));
    d.Normalize();
    nrm = Unit(((Rot*)(hit + 0x40))->Fwd());
    float dot = (d * nrm).Ref().Sum();
    if (dot >= 0.0f) {
        float k = dot + dot;
        d = Vec3f(nrm.x * k - d.x, nrm.y * k - d.y, nrm.z * k - d.z);
        d *= 10.0f;
    } else {
        d = F(Vec3f, F(char*, o, 0x374), 0x34) - F(Vec3f, hit, 0x34);
        d.Normalize();
        Vec3f* pd = &d;
        pd->x = 0.0f;
        pd->y = 0.0f;
        pd->z = 0.0f;
        pd->y = fn_801CDFCC(&lbl_80405F88, 0.3f, 1.0f);
        d *= 10.0f;
    }
    F(Vec3f, o, 0x64) = d;
    F(char*, o, 0x28) = hit;
    F(int, o, 0x42c) = 0;
    F(int, F(char*, o, 0x34c), 0xc) = 0;
    F(int, o, 0x460) = 0;
    F(int, o, 0x45c) = 1;
    float t = lbl_803D5280;
    F(float, o, 0x364) = t;
    F(float, o, 0x360) = t + 0.5f;
    ((Proj*)o)->Settle();
    ((Proj*)o)->Rest();
}
