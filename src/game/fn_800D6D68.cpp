#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_800D3B44(void*);     // distance to the ground below an object
extern "C" int fn_801C0D58(void*, float);
struct Creature {
    char p0[0x64];
    Vec3f vel;              // +0x64
    char p70[0x534 - 0x70];
    F32 f534;               // +0x534
    char p538[0x8e8 - 0x538];
    GP(void) sound0;        // +0x8e8
    GP(void) sound1;        // +0x8ec
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
extern "C" int fn_800D6D68(Creature* p, float t)
{
    int done;
    Vec3f v(0.0f, 0.0f, 0.0f);
    float r = fn_800D3B44(p);
    if (!(r <= t)) {
        fn_801C0D58(p->sound0, 1.0f);
        fn_801C0D58(p->sound1, 1.0f);
        p->vel = v;
        p->f534 = -0.5f;
        done = 1;
    } else {
        r = t - r;
        r /= t;
        r = 1.0f - r;
        fn_801C0D58(p->sound0, r);
        fn_801C0D58(p->sound1, r);
        SetY(v, 0.2f);
        p->f534 = 0.0f;
        p->vel = v;
        done = 0;
    }
    return done;
}
