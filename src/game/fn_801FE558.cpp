#include "port/types.h"
#include "math/vec.h"
struct Mover { char p[0x2c]; F32 speed; char q[0x44-0x30]; Vec3f pos; };
// Advances the position at +0x44 along the direction by the speed (+0x2c) times dt; returns the new position.
extern "C" Vec3f fn_801FE558(Mover* o, Vec3f* dir, float dt)
{
    Vec3f move, p;
    move = *dir * (o->speed * dt);
    p = o->pos;
    p = p + move;
    o->pos = p;
    return p;
}
