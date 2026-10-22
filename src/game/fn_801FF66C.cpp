#include "port/types.h"
#include "game/obja0.h"
// Sets +0x28 to the negated +0x24 and refreshes +0x2c from the virtual value.
extern "C" void fn_801FF66C(char* o, float f)
{
    PORT_F(F32, o, 0x28) = -PORT_F(F32, o, 0x24);
    PORT_F(F32, o, 0x2c) = ((ObjA0*)o)->Value(f);
}
