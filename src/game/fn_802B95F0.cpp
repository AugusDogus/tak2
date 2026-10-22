#include "port/types.h"
extern "C" {
extern S32 lbl_803A95B0[3];              // entry counts per pool
char* fn_801BA0CC(int, int);             // aligned heap allocation
}
struct Pool { GP(char) base; GP(char) next; GP(char) free0; GP(char) free1; S32 count; S32 used; };
extern "C" Pool lbl_803DAF58[3];
// Allocate one block for the three 64-byte-entry pools and split it; pool 0 also gets a free list.
extern "C" void fn_802B95F0(void)
{
    int total = 0;
    int i;
    for (i = 0; i < 3; i++) total += lbl_803A95B0[i];
    char* p = fn_801BA0CC(total << 6, 8);
    for (i = 0; i < 3; i++) {
        Pool* q = &lbl_803DAF58[i];
        q->base = p;
        q->next = q->base;
        q->count = lbl_803A95B0[i];
        q->used = 0;
        q->free0 = 0;
        q->free1 = 0;
        p += lbl_803A95B0[i] << 6;
    }
    char* f = fn_801BA0CC(lbl_803A95B0[0] << 2, 8);
    lbl_803DAF58[0].free0 = f;
    lbl_803DAF58[0].free1 = f;
}
