#include "port/types.h"
#include "game/vtab.h"
struct Slot { char a[4]; U32 id; char d[0x80]; };
extern "C" {
extern GP(Slot) lbl_803D6EC4[];
void WindMgr__FreeEntry(void* p);
}
extern "C" void fn_8028A934(unsigned h)
{
    Slot* s = &lbl_803D6EC4[0][h >> 16];
    if (s->id == h) WindMgr__FreeEntry(s);
}
