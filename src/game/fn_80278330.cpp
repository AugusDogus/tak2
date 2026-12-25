#include "port/types.h"
#include "game/vtab.h"
// Clears the fields.
extern "C" void LightMgr__Clear(char* o)
{
    int z = 0;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 0xc) = z;
    PORT_F(S32, o, 0x10) = z;
    PORT_F(S32, o, 8) = z;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 0x30) = z;
    PORT_F(S32, o, 0x14) = z;
    PORT_F(S32, o, 0x38) = z;
}
