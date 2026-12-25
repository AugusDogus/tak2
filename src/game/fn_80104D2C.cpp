#include "port/types.h"
#include "math/vec.h"
struct C { char pad[0x14]; Vec3f a, b, c; S32 m38; F32 m3c, m40, m44, m48, m4c, m50, m54, m58, m5c; S32 m60; F32 m64, m68; };
extern "C" void fn_80104D2C(C* p) { p->a.Set(0.0f, 90.0f, 0.0f); p->b.Set(0.0f, 0.0f, 0.0f); p->c.Set(0.0f, 0.0f, 0.0f); p->m54 = 0.0f; p->m3c = 0.0f; p->m40 = 1.5f; p->m44 = 0.0f; p->m48 = 3.0f; p->m38 = 2; p->m4c = 0.0f; p->m50 = 2.0f; p->m58 = 0.0f; p->m60 = 0; p->m64 = 0.0f; p->m68 = 0.0f; }
