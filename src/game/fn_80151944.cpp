// ppcdiff-run: --sane PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_ARGS=f1=5000.0
// ppcdiff-run: --sane PPC_ARGS=f1=-7.5
// ppcdiff-run: --sane PPC_ARGS=f1=9.0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
extern float lbl_80406F68;               // pi
extern float lbl_80406F6C;               // 2 pi
}
static inline float WrapPi(float a) {
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}
// Equivalent (89%): the literal pool 0x803640DC-0x803640EC is private but the matrix store scheduling was not reproduced.
// Places the component's owner (+0) at pos with heading yaw: an out-of-range yaw (beyond +-1000) is taken as 0, the
// angle wrapped to [-pi, pi] and stored at +0x36c, the rotation (+0x40) rebuilt as a yaw matrix, and the velocity
// (+0x64) and angular velocity (+0x70) cleared.
extern "C" void fn_80151944(char* c, Vec3f* pos, float yaw)
{
    if (OGt(yaw, 1000.0f) || !OGe(yaw, -1000.0f)) yaw = 0.0f;
    yaw = WrapPi(yaw);
    F(F32, F(GP(char), c, 0), 0x36c) = yaw;
    char* o = F(GP(char), c, 0);
    float a = F(F32, o, 0x36c);
    Mtx33* m = &F(Mtx33, o, 0x40);
    float s = fn_8018D424(a);
    float co = fn_8018D25C(a);
    m->m[0] = co;
    m->m[1] = 0.0f;
    m->m[2] = -s;
    m->m[3] = 0.0f;
    m->m[4] = 1.0f;
    m->m[5] = 0.0f;
    m->m[6] = s;
    m->m[7] = 0.0f;
    m->m[8] = co;
    F(Vec3f, F(GP(char), c, 0), 0x34) = *pos;
    F(Vec3f, F(GP(char), c, 0), 0x64).Set(0.0f, 0.0f, 0.0f);
    F(Vec3f, F(GP(char), c, 0), 0x70).Set(0.0f, 0.0f, 0.0f);
}
