#include "port/types.h"
extern "C" int fn_80264A50(int h, int v);
// Forwards the handle (+4) and the slot (+8).
extern "C" int fn_8023DDE4(char* o)
{
    return fn_80264A50(PORT_F(S32, o, 4), PORT_F(S32, o, 8));
}
