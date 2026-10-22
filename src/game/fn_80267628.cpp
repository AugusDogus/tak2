#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80381E3C[];
extern char lbl_80382570[];
void fn_80268384(void* o, int, int);
}
// Constructor: base init, table pointer (+0x54) and the default (+0x58).
extern "C" char* fn_80267628(char* o, int pa4, int pa5)
{
    fn_80268384(o, pa4, pa5);
    float k = lbl_80381E3C[0];
    PORT_F(char*, o, 0x54) = lbl_80382570;
    PORT_F(F32, o, 0x58) = k;
    return o;
}
