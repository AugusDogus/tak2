#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80262700(void* p, float f);
// Applies the value (+0x58) to the member (+8) when present.
extern "C" void fn_802676F8(char* o)
{
    char* m = PORT_F(char*, o, 8);
    if (m) fn_80262700(m, PORT_F(F32, o, 0x58));
}
