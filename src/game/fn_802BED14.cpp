#include "port/types.h"
struct Entry { U16 start, size; S32 user; };
struct Table { Entry e[30]; U16 n; };
extern "C" {
extern GP(Table) gGfxState244;
extern S32 lbl_803DAFA0[8];
extern S32 lbl_804060C0;
void MemDebugStub(void*);
}
// Allocate the 30-entry range table (start 1 + 100 i, size 100), clear the 8 slots.
extern "C" void TexBind__InitTable(void)
{
    Table* t = (Table*)operator new(0xf4);
    t->n = 0;
    Entry* e = t->e;
    int s = 1;
    for (int i = 0; i < 30; i++) {
        e->start = s;
        e->size = 100;
        s += 100;
        e->user = 0;
        e++;
    }
    gGfxState244 = t;
    MemDebugStub(t);
    for (int k = 7; k >= 0; k--) lbl_803DAFA0[k] = 0;
    lbl_804060C0 = 0;
}
