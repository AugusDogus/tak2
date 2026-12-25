#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
extern F32 lbl_803471A4[], lbl_803471A8[];
void fn_80205B5C(char*, float, float, float);
void CEnemy_SetState(char*, int);
}

static inline Vec3f Rot(const Vec3f& v, const Mtx33& M) {
    return Vec3f(v.x * M.m[0] + M.m[3] * v.y + M.m[6] * v.z,
                 v.x * M.m[1] + M.m[4] * v.y + M.m[7] * v.z,
                 v.x * M.m[2] + M.m[5] * v.y + M.m[8] * v.z);
}

// Script (thing, object): align thing with the object's heading, offset it (0, 3, 3) in the
// object's frame (+0x64) and send it event 0x1b.
extern "C" void Enemy__SetSpawnedHeadingAndVelocity(char* a, void* b) {
    char* t = (char*)ts_PopInt(a, b);
    char* o = ts_PopActor(a, b, 1);
    fn_80205B5C(t, F(float, o, 0x2a4), lbl_803471A4[0], lbl_803471A4[0]);
    Vec3f v;
    Vec3f* pv = &v;
    pv->x = lbl_803471A4[0];
    pv->y = pv->z = lbl_803471A8[0];
    v = Rot(v, F(Mtx33, o, 0x40));
    F(Vec3f, t, 0x64) = v;
    CEnemy_SetState(t, 0x1b);
}
