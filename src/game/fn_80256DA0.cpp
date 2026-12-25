#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_80381058[]; }
// Initialises the fields (table pointer at +4, capacity 7).
extern "C" char* SurfaceType__Construct(char* o)
{
    int z = 0;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 0xc) = z;
    PORT_F(char*, o, 4) = lbl_80381058;
    PORT_F(S32, o, 8) = z;
    PORT_F(S32, o, 0x10) = 7;
    return o;
}
