#include "port/types.h"
#include "game/vtab.h"
struct Slot { U32 id; char d[0x4c]; };
extern "C" {
extern GP(Slot) lbl_803D6200[];
void fn_8028734C(void* e);
}
extern "C" void fn_80287308(unsigned h)
{
    Slot* s = &lbl_803D6200[0][h >> 16];
    if (s->id == h) fn_8028734C(s);
}
