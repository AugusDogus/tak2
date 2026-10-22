#include "port/types.h"
#include "game/vtab.h"
struct Slot { U32 id; char d[0x48]; S32 v; };
extern "C" { extern GP(Slot) lbl_803D6200[]; }
extern "C" int fn_80287730(unsigned h)
{
    Slot* s = &lbl_803D6200[0][h >> 16];
    if (s->id != h) return 0;
    return s->v;
}
