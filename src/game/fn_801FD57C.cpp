#include "port/types.h"
extern "C" float fn_8026BB1C(void* p);
// Scales the value of the object at +4 by the argument into +0x1c.
extern "C" void fn_801FD57C(char* o, float f)
{
    char* p = PORT_F(char*, o, 4);
    if (p) PORT_F(F32, o, 0x1c) = f * fn_8026BB1C(p);
}
