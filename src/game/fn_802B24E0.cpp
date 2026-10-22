#include "port/types.h"
struct Slot { S32 value; S32 dirty; S32 locked; };
extern "C" Slot lbl_803DABB8[][7];       // per channel, 7 slots
extern "C" void fn_802B20BC(void);
// Set slot j of channel i to v (clean).
extern "C" void fn_802B24E0(int i, int j, int v)
{
    Slot* s = &lbl_803DABB8[i][j];
    s->value = v;
    s->dirty = 0;
    fn_802B20BC();
}
