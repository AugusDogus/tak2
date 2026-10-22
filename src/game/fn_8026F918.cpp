#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_8026F918(char* o, Vec3f* out)
{
    char* b = o + 0x10;
    Vec3f t(PORT_F(F32, b, 0x30), PORT_F(F32, b, 0x34), PORT_F(F32, b, 0x38));
    *out = t;
}
