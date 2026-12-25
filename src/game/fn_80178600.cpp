#include "port/types.h"
struct Key { S32 id; S32 state; };
struct Combo { char pad0[0x14]; S32 kind; S32 n18; Key keys[8]; };
struct Hist {
    char pad0[0x60];
    S32 n;                               // +0x60 next slot
    Key ring[32];                        // +0x64
};
// Whether the recent input history (s) satisfies a combo: the steps in front of the first key 0x14 (or up to and
// including the first step of state 0) must each be found among the newest history entries, walking back from the
// write position: first the run of state-1/3 entries (matching steps of state 0..3), then, if that run ended on a
// state-4 entry, the run of state-4 entries (matching steps of state 4 or 2). Every other step counts as satisfied.
// The third loop only finds the first usable step, its result is not used.
extern "C" int fn_80178600(Hist* s, Combo* q)
{
    S32 done[8];
    int i;
    for (i = 0; i <= 7; i++) {
        if (q->keys[i].id == 0x14) break;
        done[i] = 0;
        if (q->keys[i].state == 0) {
            i++;
            break;
        }
    }
    for (; i <= 7; i++) done[i] = 1;
    for (i = 0; i <= 7; i++) {
        if (q->keys[i].state == 1 || q->keys[i].state == 2 || q->keys[i].state == 3 || (q->keys[i].state == 0 && q->keys[i].id != 0x14)) break;
    }
    int hold = 0;
    int k;
    for (i = s->n - 1; i >= s->n - 0x20; i--) {
        k = i;
        if (k < 0) k += 0x20;
        int state = s->ring[k].state;
        if (state == 0) break;
        if (state == 1 || state == 3) {
            int any = 0;
            for (int m = 0; m < 8; m++) {
                if (q->keys[m].id == s->ring[k].id && (U32)q->keys[m].state <= 3) {
                    done[m] = 1;
                    any = 1;
                }
            }
            if (!any) break;
        } else if (state == 4) {
            hold = 1;
            break;
        }
    }
    if (hold) {
        for (; i >= s->n - 0x20; i--) {
            k = i;
            if (k < 0) k += 0x20;
            if (s->ring[k].state == 4) {
                int any = 0;
                for (int m = 0; m < 8; m++) {
                    if (q->keys[m].id == s->ring[k].id && (q->keys[m].state == 4 || q->keys[m].state == 2)) {
                        done[m] = 1;
                        any = 1;
                    }
                }
                if (!any) break;
            } else break;
        }
    }
    for (int m = 0; m < 8; m++)
        if (!done[m]) return 0;
    return 1;
}
