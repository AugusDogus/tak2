#include "port/types.h"
struct Slot { GP(Slot) prev; GP(Slot) next; char pad[8]; GP(struct Set) owner; U32 mask; };
struct Set {
    GP(Slot) head;
    char pad[4];
    U32 all;
    U32 bit;
    S32 lo;
    S32 hi;
    U32 used;
    U32 live;
    GP(Slot) at[32];
};
// Link slot s into the set under `mask` (masked by the set's own mask): marks each newly covered bucket live and widens the lo/hi range.
extern "C" void CEventDispatcher_Register(Set* set, Slot* s, unsigned mask)
{
    if (s->owner) return;
    unsigned m = mask & set->all;
    s->owner = set;
    s->mask = m;
    Slot* h = set->head;
    if (h == 0) {
        s->next = 0;
        s->prev = 0;
    } else {
        s->prev = 0;
        s->next = h;
        h->prev = s;
    }
    unsigned live = set->live & ~m;
    set->head = s;
    unsigned used = set->used;
    unsigned nu = used | m;
    unsigned chg = used ^ nu;
    set->live = live;
    if (chg != 0) {
        unsigned bit = 1;
        for (int i = 0; i < 32; i++, bit <<= 1) {
            if (chg & bit) {
                set->live = set->live | bit;
                set->at[i] = s;
                if (i < set->lo) {
                    set->bit = bit;
                    set->lo = i;
                }
                if (i > set->hi) set->hi = i;
            }
        }
    }
    set->used = set->used | m;
}
