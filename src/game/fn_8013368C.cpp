#include "port/types.h"
#include "math/vec.h"
struct Vel : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Pl { char pad[0x64]; Vec3f pos; };
struct P { GP(Pl) pl; char p4[0x2864]; Vec3f base; char p2874[0x3c]; Vel vel; };
extern "C" void fn_8013368C(P* p, Vec3f* a, Vec3f* b, Vec3f* out)
{
    p->pl->pos = *b;
    *out = *a - p->base;
    p->vel.Zero();
}
