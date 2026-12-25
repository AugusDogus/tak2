#include "port/types.h"
#include "math/vec.h"
struct O { char pad[0x34]; Vec3f pos; Mtx33 m; }; struct C2 { char pad[0x10]; GP(O) o; char pad2[0xc]; Vec3f a, b; };
extern "C" void fn_801023F8(C2* p) { Vec3f* a = &p->a; *a = p->o->pos; a->y += 0.5f; p->b.Set(0.0f, 0.0f, -2.0f); p->b = p->b * p->o->m; p->b += p->a; }
