#include "port/types.h"
struct Item { S32 level; S32 index; S32 pad8; S32 padc; S32 hidden; S32 found; char pad[0x28 - 0x18]; };
extern "C" Item lbl_8039A5CC[];
struct List { char pad[0x1a0]; S32 curLevel; S32 sel; S32 selIndex; S32 count; S32 n; };

// Turn the 1-based list selection into a collectible index (-1 and no selection if none).
extern "C" void fn_80061614(List* s)
{
    if (!s->sel) {
        s->selIndex = -1;
        return;
    }
    for (int i = 0; i < s->count; i++) {
        if (lbl_8039A5CC[i].index == s->sel - 1) {
            s->selIndex = i;
            return;
        }
    }
    s->sel = 0;
    s->selIndex = -1;
}
