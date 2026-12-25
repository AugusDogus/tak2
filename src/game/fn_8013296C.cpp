// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0
// ppcdiff-run: --sane PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Vec3 : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct State {
    char p0[0x27f8];
    F32 speed;
    char p27fc[0xb4];
    Vec3f push;
};
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Collision response direction of a player ability block (s): `dir` is laid into the plane of normal n (its y solved
// from the plane equation) and normalised into +0x28b0; it is then scaled by the mass-weighted speed
// (m1 * +0x27f8 + m2 * (v . dir)) / (m1 + m2), or zeroed when the masses sum to ~0.
extern "C" void fn_8013296C(State* s, Vec3f* dir, Vec3f* n, Vec3f* v, float m1, float m2)
{
    s->push = *dir;
    SetY(s->push, (-(s->push.x * n->x) - Z(s->push) * n->z) / n->y);
    NormFast(s->push);
    float sum = m1 + m2;
    if (!IsZero(sum, 1.0f)) {
        s->push *= 1.0f / sum * (m1 * s->speed + m2 * Dot(*v, s->push));
    } else {
        Zero(s->push);
    }
}
