#include "port/types.h"
extern "C" {
extern GP(char) lbl_8040594C;
void fn_802E83FC(void* g, int h, float);
}
// Updates the effect (+0x3f4) when present.
extern "C" void fn_8020B614(char* o, float pf1)
{
    int h = PORT_F(S32, o, 0x3f4);
    if (h) fn_802E83FC(lbl_8040594C, h, pf1);
}
