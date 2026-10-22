#include "port/types.h"
struct Inv { GP(char) owner; GP(char) items[0x6a]; S32 cur; };
static inline int Next(int i)
{
    unsigned n = i + 1;
    int r = 1;
    if (!(n > 0x69)) r = n;
    return r;
}
// A free slot: the selected one if empty, else the next empty one after it; 0 when full.
extern "C" int fn_800864C0(Inv* v)
{
    if (v->cur != 0x6a && !v->items[v->cur]) return v->cur;
    int start = v->cur;
    int i = Next(start);
    do {
        if (!v->items[i]) return i;
        i = Next(i);
    } while (i != start);
    return 0;
}
