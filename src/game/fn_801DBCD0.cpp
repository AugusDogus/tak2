#include "port/types.h"
extern "C" {
extern F32 lbl_8037C9A8[];
float ts_PopFloat(void* o, int ch);
int fn_801E236C(char* g, F32* buf, float f, int n);
}
struct V3 { F32 x, y, z; };
// Passes the owner's block, a vector buffer (y = channel float), a count of 2 and the default value to fn_801E236C.
extern "C" void Floater__MoveToYPos(char* o, int ch)
{
    V3 v;
    char* g = PORT_F(char*, o, 0xc8);
    v.y = ts_PopFloat(o, ch);
    fn_801E236C(g, &v.x, lbl_8037C9A8[0], 2);
}
