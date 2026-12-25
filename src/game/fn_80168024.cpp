// ppcdiff-run: PPC_VZERO=20
// ppcdiff-run: PPC_POKE=a2+8=0x92000000,0x920003f0=0x92001000,0x92001004=0x92002000,0x92002010=0,0x92002014=0x7e001000 PPC_AFTER=V@7e001000:a2+0x20=0x0000ff00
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
