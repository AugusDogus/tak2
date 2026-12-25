#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_8021428C(void* a, Vec3f* b, void* c, int d);
// Passes the sum of the two vectors (+0x10, +0x1c) to fn_8021428C.
extern "C" void Camera__ComputeScriptedLookAt(char* o, int d)
{
    Vec3f t = PORT_F(Vec3f, o, 0x10) + PORT_F(Vec3f, o, 0x1c);
    fn_8021428C(o + 0x10, &t, o + 0x28, d);
}
