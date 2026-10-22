#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float fn_8025E404(void* p);
float fn_8025E4D0(void* p);
}
// Reloads the two values (+0x2c, +0x30) from the object at +4.
extern "C" void fn_80268A1C(char* o)
{
    PORT_F(F32, o, 0x2c) = fn_8025E404(PORT_F(char*, o, 4));
    PORT_F(F32, o, 0x30) = fn_8025E4D0(PORT_F(char*, o, 4));
}
