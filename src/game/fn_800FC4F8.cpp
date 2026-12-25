// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0x3f800000
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0x43b40000
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0xc3b40000
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0x447a0001
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0x42c80000
#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80406F88, lbl_80406F68, lbl_80406F6C, lbl_80406F8C;
extern "C" void fn_800F647C(char*, F32*, float, float);
struct O { char pad[0x34]; Vec3f pos; };
static inline void Query(char* q, F32* o, const Vec3f& v) { fn_800F647C(q, o, v.x, v.z); }
struct Rot { F32 x, y, z; void SetY(float a) { y = a; } };
struct C { char pad[0x10]; GP(O) o; char pad14[0x10]; Rot rot; char q[4]; };
static inline float WrapPi(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_800FC4F8(C* p) {
    Vec3f v = p->o->pos;
    F32 o;
    Query(p->q, &o, v);
    p->rot.SetY(WrapPi(o * lbl_80406F88) * lbl_80406F8C);
}
