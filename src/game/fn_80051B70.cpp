#include "port/types.h"
struct Page { char d[0x198]; virtual ~Page(); };
struct Pair { GP(Page) a; GP(Page) b; };
extern "C" {
extern Pair lbl_803BF7E8[];
}

// Delete both pages of pair i and clear them.
extern "C" void fn_80051B70(int i) {
    Pair* p = &lbl_803BF7E8[i];
    delete p->a;
    delete p->b;
    p->a = 0;
    p->b = 0;
}
