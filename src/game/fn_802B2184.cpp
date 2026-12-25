#include "port/types.h"
struct Slot { S32 value; S32 dirty; S32 locked; };
extern "C" {
extern Slot lbl_803DABB8[][7];           // per channel, 7 slots
extern S32 lbl_80405848;                 // flush pending
extern S32 lbl_80405858;                 // current channel
void fn_802B1C94(void);                  // flush
void fn_802C0A90(int);                   // select channel
void fn_802C0A98(int, int); void fn_802C0AC0(int, int); void fn_802C0B04(int, int);
void fn_802C0B2C(int, int); void fn_802C0B54(int, int); void fn_802C0B7C(int, int);
void fn_802C0BA4(int, int);
}
// Apply value v to slot j of channel i unless the slot is locked or already clean with that value.
extern "C" void TextureStageState__Change(int i, int j, int v)
{
    Slot* s = &lbl_803DABB8[i][j];
    if (s->locked) return;
    if (s->value == v && !s->dirty) return;
    if (lbl_80405848) fn_802B1C94();
    if (i != lbl_80405858) fn_802C0A90(i);
    switch (j) {
    case 0: fn_802C0A98(i, v); break;
    case 1: fn_802C0AC0(i, v); break;
    case 2: fn_802C0B04(i, v); break;
    case 3: fn_802C0B2C(i, v); break;
    case 4: fn_802C0B54(i, v); break;
    case 5: fn_802C0B7C(i, v); break;
    case 6: fn_802C0BA4(i, v); break;
    }
}
