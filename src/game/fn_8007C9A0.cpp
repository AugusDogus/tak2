#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_803D5280[];        // game time
struct Rng { S32 a, b; };
extern Rng lbl_80405F88;          // random generator
float fn_801CDFCC(Rng*, float, float);    // random float in [a, b)
}
struct Proj { char pad[0x30]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void Settle(); virtual void w18(); virtual void w19(); virtual void Rest(); };

struct Stage { char pad[0xc]; S32 state; };
struct Ball {
    char pad0[0x28]; GP(char) surface; char pad2c[0x34 - 0x2c]; Vec3f pos; char pad40[0x64 - 0x40]; Vec3f vel; char pad70[0x34c - 0x70];
    GP(Stage) stage; char pad350[0x360 - 0x350]; F32 endTime; F32 startTime; char pad368[0x374 - 0x368]; GP(char) owner;
    char pad378[0x42c - 0x378]; S32 m42c; char pad430[0x45c - 0x430]; S32 m45c; S32 m460;
};
#define B ((Ball*)o)
struct Rot { F32 m[9]; Vec3f Row(int i) const { return Vec3f(m[i * 3], m[i * 3 + 1], m[i * 3 + 2]); } };
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f Reflect(const Vec3f& d, const Vec3f& n, float k) { return Vec3f(n.x * k - d.x, n.y * k - d.y, n.z * k - d.z); }
static inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; NormFast(Self(r)); return r; }

// Bounce off a surface object: reflect the reversed velocity about the surface's forward axis
// (+0x40 row 2) when it faces us, otherwise pop straight up by a random amount; set speed 10,
// attach to the surface (+0x28) and start the rest timer. The incoming normal is overwritten by
// the surface axis, and the away-direction computed in the else branch is discarded, as in the
// original (owns its literals).
extern "C" void fn_8007C9A0(char* o, int, Vec3f* n, char* hit)
{
    Vec3f d;
    Vec3f nrm(*n);
    Vec3f& v = B->vel;
    d = Vec3f(-v.x, -v.y, -v.z);
    d.Normalize();
    nrm = Unit(((Rot*)(hit + 0x40))->Row(2));
    float dot = (d * nrm).Ref().Sum();
    if (dot >= 0.0f) {
        d = Reflect(d, nrm, dot + dot);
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
    B->vel = d;
    B->surface = hit;
    B->m42c = 0;
    B->stage->state = 0;
    B->startTime = B->endTime = lbl_803D5280[0];
    B->m45c = 1;
    B->m460 = 0;
    B->endTime += 0.5f;
    ((Proj*)o)->Settle();
    ((Proj*)o)->Rest();
}
