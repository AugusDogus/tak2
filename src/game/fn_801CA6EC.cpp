#include "port/types.h"
#include "game/vtab.h"
// A listener: slot 1 receives (mask, a, b). Listener chains: next at +4, own mask at +0x14, vptr at +0x18.
struct Listener {
    GP(Listener) prev;
    GP(Listener) next;
    char pad[8];
    GP(void) owner;
    U32 mask;
    VS1(a) virtual void Handle(int mask, int a, int b);
};
struct Set {
    GP(Listener) head;
    char pad[4];
    U32 all;
    U32 bit;
    S32 lo;
    S32 hi;
    U32 used;
    U32 live;
    GP(Listener) at[32];
};
// Deliver (mask, a, b) to one listener, or when none is given to every listener of the set covered by mask.
extern "C" void CEventDispatcher_Send(Set* set, int mask, int a, int b, Listener* only)
{
    if (only) {
        only->Handle(mask, a, b);
        return;
    }
    unsigned m = mask & set->all;
    if (m & set->used) {
        if ((m & set->live) == m) {
            int i = set->lo;
            unsigned bit = set->bit;
            char* q = (char*)(i * 4 + 0x20);
            q += (long)set;   // (long): 32-bit on the console, pointer-sized on the host (was (int): truncated the host pointer)
            GP(Listener)* slot = (GP(Listener)*)q;
            for (; i <= set->hi; slot++, i++, bit <<= 1) {
                if (m & bit) {
                    (*slot)->Handle(mask, a, b);
                    m ^= bit;
                    if (m == 0) break;
                }
            }
        } else {
            for (Listener* n = set->head; n; n = n->next)
                if (n->mask & m) n->Handle(mask, a, b);
        }
    }
}
