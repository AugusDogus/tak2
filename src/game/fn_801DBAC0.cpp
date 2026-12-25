#include "port/types.h"
extern "C" {
extern F32 lbl_8037C99C[];
int ts_PopInt(void* o, int ch);
}
struct V3 { F32 x, y, z; };
// Sets the owner's active flag (+0x4b0) from the channel value (and the +0x410 word); clears its vector (+0x70) when switched off.
extern "C" void Floater__SetFollowingPath(char* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    char* g = PORT_F(char*, o, 0xc8);
    int on = 0;
    if (flag && PORT_F(S32, g, 0x410)) on = 1;
    PORT_F(S32, g, 0x4b0) = on;
    if (!flag) {
        V3* p = (V3*)(g + 0x70);
        float k = lbl_8037C99C[0];
        p->x = k;
        p->y = k;
        p->z = k;
    }
}
