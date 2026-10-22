#include "port/types.h"
struct Btn { S32 a, b; };
struct Pad { Btn btn[26]; };
struct Rec {
    GP(Pad) pad;
    char p4[0x98 - 4];
    S32 map[26];
    S32 latched[26];
    S32 x168[26];
};
// Pad button table: btn[m].a is the previous state, the next word (read through a Pad view
// shifted by one int) the current one.
#define EDGE(b, m) int on = 0; { if (!b->btn[m].a) on = ((Pad*)((S32*)(b)->btn + 1))->btn[m].a == 1; }

// Whether logical button i was pressed this frame (not held last frame, held now); raw, or filtered by the latch tables.
extern "C" int fn_800543DC(Rec* r, int i, int raw) {
    Pad* b = r->pad;
    if (!b) return 0;
    if (raw) {
        int m = r->map[i];
        EDGE(b, m);
        return on;
    }
    if (r->latched[i]) {
        int m = r->map[i];
        int res = 0;
        EDGE(b, m);
        if (on && r->x168[m]) res = 1;
        return res;
    } else {
        int m = r->map[i];
        int res = 0;
        EDGE(b, m);
        if (on && !r->x168[m]) res = 1;
        return res;
    }
}
