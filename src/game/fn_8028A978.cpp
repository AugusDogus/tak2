#include "port/types.h"
#include "game/vtab.h"
struct Slot { char a[2]; U16 f; U32 id; char d[0x80]; };
extern "C" { extern GP(Slot) lbl_803D6EC4[]; }
extern "C" void WindMgr__SetEnabledByHandle(unsigned h, int on)
{
    Slot* s = &lbl_803D6EC4[0][h >> 16];
    if (s->id != h) return;
    if (on) s->f = s->f | 0x200;
    else s->f = s->f & 0xfdff;
}
