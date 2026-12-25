#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Result of a ground query: surface normal +0x14, surface kind +0x22 (0xff: none).
struct Ground {
    S32 f0;
    S32 f4;
    char pad8[0xc];
    Vec3f normal;
    char pad20[2];
    U8 kind;
    char pad23[0x25];
    Ground() { f4 = 0; }
};
struct Body { char pad[4]; VS1(a) virtual void GetGround(Ground*); };
struct Rider { char pad[0x3f0]; GP(Body) body; };
struct State { char pad[8]; GP(Rider) rider; };
// Normal of the ground below the rider, straight up when there is none.
extern "C" Vec3f fn_80168024(State* s)
{
    PORT_TEMP0(Ground, g);
    s->rider->body->GetGround(&g);
    if (g.kind != 0xff) return g.normal;
    return Vec3f(0.0f, 1.0f, 0.0f);
}
