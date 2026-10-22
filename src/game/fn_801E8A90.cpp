#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern GP(char) lbl_804055C4; extern F32 lbl_8037CC4C[]; }
struct Pad { VS8(a) VS2(b) virtual char* Get(int i); };   // slot 10
// Returns the value (+0xa0) of the pad entry for the index at +0x580 when it has one (+0xdc), else the constant.
extern "C" float fn_801E8A90(char* o)
{
    char* e = ((Pad*)lbl_804055C4)->Get(PORT_F(S32, o, 0x580));
    float r;
    if (PORT_F(S32, e, 0xdc)) r = PORT_F(F32, e, 0xa0);
    else r = lbl_8037CC4C[0];
    return r;
}
