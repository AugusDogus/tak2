#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803810A8[];
int fn_801CE59C(void* o);
}
// Constructor: base init, table pointer and cleared fields.
extern "C" char* SurfacePairMap__Construct(char* o)
{
    fn_801CE59C(o);
    int z = 0;
    PORT_F(S32, o, 0x14) = z;
    PORT_F(S32, o, 0x18) = z;
    PORT_F(S32, o, 0x1c) = z;
    PORT_F(S32, o, 0x20) = z;
    PORT_F(S32, o, 0x24) = z;
    PORT_F(char*, o, 0x10) = lbl_803810A8;
    return o;
}
