// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a5=0,f1=0.016 PPC_POKE=a1+0x5dc=0x3a83126f,a1+0x5d8=0x3a83126f
// ppcdiff-run: --sane PPC_ARGS=a5=0,f1=0.016 PPC_POKE=a1+0x5dc=0x3a83126f,a1+0x5d8=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=a5=1,f1=0.016 PPC_POKE=a1+0x5dc=0x3a83126f,a1+0x5d8=0x42c80000
// ppcdiff-run: --sane PPC_ARGS=a5=1,f1=0.0 PPC_POKE=a1+0x5dc=0x3a83126f
// ppcdiff-run: --sane PPC_ARGS=a5=1,f1=0.016 PPC_POKE=a1+0x5dc=0x42c80000
#include "port/types.h"
#include "math/vec.h"
struct Tuning { char p0[0x20]; F32 drag; };
struct Swim {
    char p0[8];
    GP(Tuning) cfg;
    char pc[0x5cc];
    F32 minSq;       // 0x5d8: squared speed below which only a forced step moves
    F32 stopSq;      // 0x5dc: squared speed below which nothing moves
};
// Drag-limited step of the swim state for the wanted velocity v over dt: nothing (result 0) below the squared speed
// stopSq, or below minSq unless forced. Otherwise the speed is damped by the implicit quadratic-drag factor
// (sqrt(k + 0.25) - 0.5) / k with k = |v| * drag * dt; the damped velocity goes to *vel, its step (times dt) to
// *step, and 1 is returned.
extern "C" int fn_80150430(Swim* s, Vec3f* v, float dt, Vec3f* step, Vec3f* vel, int force)
{
    float m2 = (*v * *v).Ref().Sum();
    if (m2 < s->stopSq || (!force && m2 < s->minSq)) return 0;
    float k = fn_8018CF54(m2) * s->cfg->drag * dt;
    float r = fn_8018CF54(k + 0.25f) - 0.5f;
    if (IsZero(k, r)) return 0;
    *vel = *v * (r / k);
    *step = *vel * dt;
    return 1;
}
