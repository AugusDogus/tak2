#include "port/types.h"
extern "C" {
extern F32 lbl_8037C9A8[];
float fn_802AB6B8(void* o, int ch);
void fn_801E236C(char* g, F32* buf, int n, float f);
}
struct V3 { F32 x, y, z; };
// Passes the owner's block, a vector buffer (y = channel float), a count of 2 and the default value to fn_801E236C.
extern "C" void fn_801DBCD0(char* o, int ch)
{
    V3 v;
    char* g = PORT_F(char*, o, 0xc8);
    v.y = fn_802AB6B8(o, ch);
    fn_801E236C(g, &v.x, 2, lbl_8037C9A8[0]);
}
