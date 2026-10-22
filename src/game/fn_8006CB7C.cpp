#include "port/types.h"
extern "C" void fn_802F7BEC(char*, int);
struct Slot { char d[0x228]; };
struct Game { char pad[0x1684]; Slot slots[2]; char pad1ad4[0x1ad4 - 0x1684 - 2 * 0x228]; S32 sel[2]; S32 cur; };
// Activate light set sel[i] unless it is already the current one.
extern "C" void fn_8006CB7C(Game* g, int i)
{
    if (g->sel[i] != g->cur) {
        fn_802F7BEC((char*)&g->slots[g->sel[i]], 1);
        g->cur = g->sel[i];
    }
}
