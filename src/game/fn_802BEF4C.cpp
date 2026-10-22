#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Slot { char pad[0xa0]; U16 flags; char pad2[6]; };
struct Entry { U16 start, size; GP(Slot) slots; };
struct Table { Entry e[30]; U16 n; };
extern "C" {
extern GP(Table) lbl_804058EC;
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801BADE8(void*);
}
// Allocate an id: first range with free slots (its 100-slot block created on demand), first
// free slot in it; 0xffff when full. Tracks the highest id handed out.
extern "C" unsigned short fn_802BEF4C(void)
{
    Table* t = lbl_804058EC;
    Entry* e = t->e;
    if (!e->size) {
        int n = 30;
        do {
            e++;
            if (e->size) break;
        } while (--n);
    }
    if (!e->slots) {
        e->slots = (Slot*)fn_801BA0CC(0x41a0, 8);
        fn_801BADE8(e->slots);
        memset(e->slots, 0, 0x41a0);
    }
    Slot* s = e->slots;
    int id;
    int i;
    for (i = 0; i < 100; s++, i++) {
        unsigned short f = s->flags;
        if (f & 1) continue;
        s->flags = f | 1;
        e->size--;
        id = e->start + i;
        goto done;
    }
    id = 0xffff;
done:
    unsigned short r = id;
    if (r > t->n) t->n = r;
    return r;
}
