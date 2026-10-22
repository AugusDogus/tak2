#include "port/types.h"
extern "C" void* memset(void*, int, unsigned long);
struct Stats {
    S32 c0, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10;   // counters
    S32 other[7];                                        // not summed
    S32 d0, d1, d2, d3, d4;                              // counters
};
struct View { char pad[0x34c]; Stats stats; };
struct Frame {
    S32 frame;                           // +0x00
    GP(View) views[10];                     // +0x04
    Stats total;                         // +0x2c
    S32 nViews;                          // +0x88
};
extern "C" Frame lbl_803D6B0C;
// Count the frame and total the render statistics of all views.
extern "C" void fn_8029BAC8(void)
{
    Frame* f = &lbl_803D6B0C;
    lbl_803D6B0C.frame++;
    if (f->nViews == 1) {
        f->total = f->views[0]->stats;
        return;
    }
    memset(&f->total, 0, sizeof(Stats));
    if (f->nViews > 1) {
        for (int i = 0; i < f->nViews; i++) {
            Stats* s = &lbl_803D6B0C.views[i]->stats;
            lbl_803D6B0C.total.c0 += s->c0;
            lbl_803D6B0C.total.c1 += s->c1;
            lbl_803D6B0C.total.c3 += s->c3;
            lbl_803D6B0C.total.c4 += s->c4;
            lbl_803D6B0C.total.c5 += s->c5;
            lbl_803D6B0C.total.c6 += s->c6;
            lbl_803D6B0C.total.c2 += s->c2;
            lbl_803D6B0C.total.c7 += s->c7;
            lbl_803D6B0C.total.c8 += s->c8;
            lbl_803D6B0C.total.c9 += s->c9;
            lbl_803D6B0C.total.c10 += s->c10;
            lbl_803D6B0C.total.d0 += s->d0;
            lbl_803D6B0C.total.d1 += s->d1;
            lbl_803D6B0C.total.d2 += s->d2;
            lbl_803D6B0C.total.d3 += s->d3;
            lbl_803D6B0C.total.d4 += s->d4;
        }
    }
}
