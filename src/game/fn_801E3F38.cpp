#include "port/types.h"
// Returns the override at +0x1f8 when set (not -1), otherwise 5 when active and +0x3b8 is clear, else 0.
extern "C" int fn_801E3F38(char* o)
{
    int v = PORT_F(S32, o, 0x1f8);
    if (v != -1) return v;
    if (!PORT_F(S32, o, 0x250)) return 0;
    int f = 1;
    if (PORT_F(S32, o, 0x3b8) == 0) f = 0;
    if (f) return 0;
    return 5;
}
