#include "port/types.h"
#include "math/vec.h"
struct Rot : Mtx33 { Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
struct Vel : Vec3f { Vec3f operator-=(const Vec3f& o) { Vec3f t = *this - o; *(Vec3f*)this = t; return t; } };
struct Actor { char p0[0x40]; Rot rot; Vel vel; };
struct Tune { char p0[0x5f4]; F32 back; };
struct State { GP(Actor) o; char p4[0xec]; GP(Tune) tune; char pf4[0x5c]; S32 f150; };
// Pushes the actor back along its facing direction and clears the state's flag.
extern "C" void WallSplatRepel(State* p)
{
    Vec3f d;
    d = p->o->rot.Fwd();
    p->o->vel -= d * p->tune->back;
    p->f150 = 0;
}
