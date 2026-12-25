// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x60]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS3(f) virtual void Release(int e); };   // vptr at +0x60, slot 43
struct List { char pad[0xc]; S32 count; S32 entry[1]; };   // the same object: `count` entries from +0x10
// Releases every stored entry (+0x10..) through the virtual and clears the count; returns 1.
extern "C" int fn_8025F50C(List* o)
{
    for (int i = 0; i < o->count; i++) {
        ((Ob*)o)->Release(o->entry[i]);
        o->entry[i] = 0;
    }
    o->count = 0;
    return 1;
}
