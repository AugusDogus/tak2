#include "port/types.h"
struct Stats { char pad[0x44]; S32 last; S32 count[2]; S32 streak; };
// Count a result k (0/1): extend the streak when it repeats (2 = any), otherwise restart it.
extern "C" void fn_800688C0(Stats* s, int k)
{
    if (s->last == k || s->last == 2) s->streak++;
    else {
        s->last = k;
        s->streak = 1;
    }
    s->count[k]++;
}
