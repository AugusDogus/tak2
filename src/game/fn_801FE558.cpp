#include "port/types.h"
#include "math/vec.h"
// Advances the position at +0x44 along the direction by the speed (+0x2c) times dt; returns the new position.
extern "C" Vec3f fn_801FE558(char* o, Vec3f* dir, float dt)
{
    Vec3f* p = (Vec3f*)(o + 0x44);
    Vec3f a = *dir * (PORT_F(F32, o, 0x2c) * dt);
    Vec3f b = *p;
    Vec3f t = b + a;
    b = t;
    *p = b;
    return t;
}
