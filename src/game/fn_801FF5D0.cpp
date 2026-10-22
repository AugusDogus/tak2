#include "port/types.h"
#include "game/obja0.h"
// Copies +0x24 to +0x28 and refreshes +0x2c from the virtual value.
extern "C" void fn_801FF5D0(char* o, float f)
{
    PORT_F(F32, o, 0x28) = PORT_F(F32, o, 0x24);
    PORT_F(F32, o, 0x2c) = ((ObjA0*)o)->Value(f);
}
