#include "port/types.h"
#include "game/obja0.h"
// Calls slot 8 with the argument scaled by the value at +0x2c.
extern "C" void fn_801FE0E8(char* o, float f)
{
    ((ObjA0*)o)->V8(PORT_F(F32, o, 0x2c) * f);
}
