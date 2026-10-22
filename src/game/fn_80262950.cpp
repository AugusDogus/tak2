#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_80381C1C[], lbl_80381C20[]; }
// Constructor: float defaults, the owner (+0x14, with its +8 at +0xc) and the handle record (+0x1c).
extern "C" char* fn_80262950(char* o, char* a, int b)
{
    float k = lbl_80381C1C[0];
    float k2 = lbl_80381C20[0];
    int z = 0;
    PORT_F(F32, o, 0) = k;
    PORT_F(F32, o, 4) = k2;
    PORT_F(S32, o, 0x10) = z;
    PORT_F(S32, o, 0xc) = PORT_F(S32, a, 8);
    PORT_F(char*, o, 0x14) = a;
    PORT_F(S32, o, 0x1c) = b;
    PORT_F(S32, o, 0x18) = z;
    return o;
}
