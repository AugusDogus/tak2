#include "port/types.h"
#include "math/vec.h"
// Recomputes the world position (+0x27c) as local (+0x288) * rotation (+0x40) + origin (+0x34).
extern "C" void fn_8020BEC4(char* o)
{
    Vec3f t = PORT_F(Vec3f, o, 0x288) * PORT_F(Mtx33, o, 0x40) + PORT_F(Vec3f, o, 0x34);
    PORT_F(Vec3f, o, 0x27c) = t;
}
