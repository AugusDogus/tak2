#include "port/types.h"
struct Slot { S32 value; S32 dirty; S32 locked; };
extern "C" Slot lbl_803DABB8[][7];       // per channel, 7 slots
// Mark slot j of channel i dirty unless it is locked.
extern "C" void fn_802B23CC(int i, int j)
{
    Slot* s = &lbl_803DABB8[i][j];
    if (!s->locked) s->dirty = 1;
}
