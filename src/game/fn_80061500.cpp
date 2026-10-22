#include "port/types.h"
struct Item { S32 level; S32 index; S32 pad8; S32 padc; S32 hidden; S32 found; char pad[0x28 - 0x18]; };
extern "C" Item lbl_8039A5CC[];
struct List { char pad[0x1a0]; S32 curLevel; S32 sel; S32 selIndex; S32 count; S32 n; };

// Number the collectibles for the list: unhidden ones from finished levels (or already found)
// first, then the hidden ones.
extern "C" void fn_80061500(List* s)
{
    s->n = 0;
    int i;
    for (i = 0; i < s->count; i++) lbl_8039A5CC[i].index = -1;
    for (i = 0; i < s->count; i++) {
        int lv = lbl_8039A5CC[i].level;
        if (lv == -1 || lv > s->curLevel) {
            if (!lbl_8039A5CC[i].found) continue;
        }
        if (lbl_8039A5CC[i].hidden) continue;
        lbl_8039A5CC[i].index = s->n++;
    }
    for (i = 0; i < s->count; i++)
        if (lbl_8039A5CC[i].hidden) lbl_8039A5CC[i].index = s->n++;
}
