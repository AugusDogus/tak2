#include "port/types.h"
struct Page { char d[0x198]; virtual ~Page(); };
struct Entry { GP(Page) p[2]; S32 x8, xc; S32 on; S32 used; char pad[0x24 - 0x18]; };
extern "C" {
extern Entry lbl_803C6B10[];
void fn_8005241C(int, int);
}
#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }

// Free entry i: delete its two pages and mark it unused.
extern "C" void fn_80052074(int i) {
    if (lbl_803C6B10[i].used) {
        for (int j = 0; j < 2; j++) SAFE_DELETE(lbl_803C6B10[i].p[j]);
        lbl_803C6B10[i].used = 0;
        lbl_803C6B10[i].on = 0;
    }
}
