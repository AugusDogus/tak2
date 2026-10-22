#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_80381460[]; }
// Constructor: table pointer at +0x34 and cleared fields.
extern "C" char* fn_8023E714(char* o)
{
    int z = 0;
    PORT_F(char*, o, 0x34) = lbl_80381460;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
    PORT_F(S32, o, 0xc) = z;
    return o;
}
