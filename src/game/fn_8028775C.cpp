#include "port/types.h"
#include "game/vtab.h"
struct Slot { U32 id; char d[0x34]; U16 f; char e[0x16]; };
extern "C" { extern GP(Slot) lbl_803D6200[]; }
extern "C" void fn_8028775C(unsigned h)
{
    Slot* s = &lbl_803D6200[0][h >> 16];
    if (s->id != h) return;
    unsigned short f = s->f;
    if ((f & 0xf) != 8) return;
    s->f = f | 0x80;
}
