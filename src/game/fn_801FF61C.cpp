#include "port/types.h"
#include "game/obja0.h"
extern "C" { extern F32 lbl_8037D154[]; }
// Sets +0x28 to the constant and refreshes +0x2c from the second virtual value.
extern "C" void fn_801FF61C(char* o, float f)
{
    PORT_F(F32, o, 0x28) = lbl_8037D154[0];
    PORT_F(F32, o, 0x2c) = ((ObjA0*)o)->Value2(f);
}
