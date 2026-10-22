#include "port/types.h"
extern "C" {
extern S32 lbl_80405F88;
extern S32 lbl_80390DF0[];         // 21 step sizes
int fn_801CDEFC(S32*, int, int);
}
struct SoundGroup {
    char name[0x10];
    S32 mode, cur, start, step;
    GP(GP(const char)) names;
    S32 count;
};

// Start a new shuffle round: (optionally random) start, random step size from the table.
extern "C" void fn_80033A40(SoundGroup* g, int reset) {
    int n = g->count;
    if (reset) {
        int r = fn_801CDEFC(&lbl_80405F88, 0, n - 1);
        g->cur = r;
        g->start = r;
    } else {
        g->start = g->cur;
    }
    g->step = lbl_80390DF0[fn_801CDEFC(&lbl_80405F88, 0, 0x14)] % n;
}
