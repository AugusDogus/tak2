#include "port/types.h"
struct Slot { S32 value; S32 dirty; S32 locked; };
extern "C" Slot lbl_803DABB8[][7];       // per channel, 7 slots
// Value of slot j of channel i.
extern "C" int fn_802B24C4(int i, int j)
{
    Slot* s = &lbl_803DABB8[i][j];
    return s->value;
}
