#include "port/types.h"
struct Slot { GP(Slot) prev; GP(Slot) next; char pad[8]; GP(void) owner; U32 mask; };
struct Set { GP(Slot) head; char pad[0x18]; U32 live; };
// Unlink s from the set's list and drop its mask bits from the live mask.
extern "C" void fn_801CA60C(Set* set, Slot* s)
{
    if (s == set->head) set->head = s->next;
    if (s->prev) s->prev->next = s->next;
    if (s->next) s->next->prev = s->prev;
    if (s->mask & set->live) set->live = set->live & ~s->mask;
    s->prev = 0;
    s->next = 0;
    s->owner = 0;
    s->mask = 0;
}
