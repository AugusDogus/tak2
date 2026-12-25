#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80406F88, lbl_80406F68, lbl_80406F6C, lbl_80406F8C;
extern "C" int Camera__TryComputeHeadingBetweenXZPoints(char*, float, float, F32*);
struct O { char pad[0x34]; Vec3f pos; };
static inline void Query(char* q, F32* o, const Vec3f& v) { Camera__TryComputeHeadingBetweenXZPoints(q, v.x, v.z, o); }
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
