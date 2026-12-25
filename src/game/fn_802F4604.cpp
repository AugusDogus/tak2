// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct Vec3f { F32 x, y, z; };
struct Mtx33 { F32 m[3][3]; };
struct Mtx44 { F32 m[4][4]; };
struct Leaf {
    GP(Mtx44) out;
    char pad[0x1c];
    Vec3f pos;
    Mtx33 rot;
    char pad2[0xb0 - 0x50];
    S32 hidden;
};
void fn_802F46E0(Leaf*, float);
void fn_802F4898(Leaf*, float);
}
static inline void Set(Mtx44* o, const Mtx33& r, const Vec3f& p)
{
    o->m[0][0] = r.m[0][0];
    o->m[0][1] = r.m[0][1];
    o->m[0][2] = r.m[0][2];
    o->m[0][3] = 0.0f;
    o->m[1][0] = r.m[1][0];
    o->m[1][1] = r.m[1][1];
    o->m[1][2] = r.m[1][2];
    o->m[1][3] = 0.0f;
    o->m[2][0] = r.m[2][0];
    o->m[2][1] = r.m[2][1];
    o->m[2][2] = r.m[2][2];
    o->m[2][3] = 0.0f;
    o->m[3][0] = p.x;
    o->m[3][1] = p.y;
    o->m[3][2] = p.z;
    o->m[3][3] = 1.0f;
}
extern "C" void fn_802F4604(Leaf* leaf, float dt)
{
    if (leaf->hidden == 0) {
        fn_802F46E0(leaf, dt);
        fn_802F4898(leaf, dt);
        Set(leaf->out, leaf->rot, leaf->pos);
    }
}
