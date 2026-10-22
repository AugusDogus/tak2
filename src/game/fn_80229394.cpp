#include "port/types.h"
#include "math/vec.h"
// Constructor: state 2; when a template is given copies its two vectors (position at +4, direction at +0x10) and caches the direction length at +0x1c.
extern "C" char* fn_80229394(char* o, char* p)
{
    PORT_F(S32, o, 0) = 2;
    if (p) {
        PORT_F(Vec3f, o, 4) = PORT_F(Vec3f, p, 0);
        PORT_F(Vec3f, o, 0x10) = PORT_F(Vec3f, p, 0xc);
        PORT_F(F32, o, 0x1c) = PORT_F(Vec3f, o, 0x10).Length();
    }
    return o;
}
