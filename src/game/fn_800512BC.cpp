#include "port/types.h"
struct Page { char d[0x198]; virtual ~Page(); };
struct Set { GP(Page) p[6]; };
extern "C" {
extern Set lbl_803BF7B8[];
}

// Delete the six pages of set i and clear them.
extern "C" void fn_800512BC(int i) {
    Set* s = &lbl_803BF7B8[i];
    delete s->p[0];
    delete s->p[1];
    delete s->p[2];
    delete s->p[3];
    delete s->p[4];
    delete s->p[5];
    for (int j = 0; j < 6; j++) s->p[j] = 0;
}
