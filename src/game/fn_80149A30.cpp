// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0=0x92000000,a1+0xf4=0x13
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0=0x92000000,a1+0xf4=5
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,a1+0xf4=0x13
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0=0x92000000,a1+0xf4=0x13
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
extern const float lbl_803634B4[];       // 0
extern const float lbl_803634B8[];       // 1
}
// Equivalent: yaw matrix store scheduling (as fn_80151944).
// Carried-object motion step (dt): the owner's rotation (+0x40) is rebuilt from its yaw (+0x36c); in carry state
// 0x13 its vertical speed (+0x68) loses gravity (+0x2d4) per step towards the base speed (+0x3a8) and the position
// (+0x34) becomes the anchor (+0x374) plus velocity * dt.
extern "C" void fn_80149A30(char* c, float dt)
{
    char* o = F(GP(char), c, 0);
    float a = F(F32, o, 0x36c);
    Mtx33* m = &F(Mtx33, o, 0x40);
    float s = fn_8018D424(a);
    float co = fn_8018D25C(a);
    m->m[0] = co;
    m->m[1] = lbl_803634B4[0];
    m->m[2] = -s;
    m->m[3] = lbl_803634B4[0];
    m->m[4] = lbl_803634B8[0];
    m->m[5] = lbl_803634B4[0];
    m->m[6] = s;
    m->m[7] = lbl_803634B4[0];
    m->m[8] = co;
    if (F(S32, c, 0xf4) == 0x13) {
        char* o2 = F(GP(char), c, 0);
        F(F32, o2, 0x68) = -F(F32, o2, 0x2d4) * dt + F(F32, o2, 0x3a8);
        char* o3 = F(GP(char), c, 0);
        F(Vec3f, o3, 0x34) = F(Vec3f, o3, 0x374) + F(Vec3f, o3, 0x64) * dt;
    }
}
