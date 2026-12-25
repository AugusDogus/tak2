#include "port/types.h"
#include "math/vec.h"
struct O { char pad[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x308]; F32 yaw; };
struct C { char pad[0x10]; Vec3f a, b; char pad28[0xc]; GP(O) o; F32 yaw; };
extern "C" Vec3f fn_8010099C(C*);
static inline Vec3f Row2(const Mtx33& m) { return Vec3f(m.m[6], m.m[7], m.m[8]); }
extern "C" void fn_80100900(C* p) { p->a = fn_8010099C(p); p->b = Row2(p->o->rot); p->yaw = p->o->yaw; }
