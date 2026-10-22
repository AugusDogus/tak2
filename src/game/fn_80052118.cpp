#include "port/types.h"
struct Page { char d[0x198]; virtual ~Page(); };
struct Entry { GP(Page) p[2]; S32 x8, xc; S32 on; S32 used; char pad[0x24 - 0x18]; };
extern "C" {
extern Entry lbl_803C6B10[];
void fn_8005241C(int, int);
}
#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }

// Switch entry i on or off.
extern "C" void fn_80052118(int i, int on) {
    if (lbl_803C6B10[i].used) {
        lbl_803C6B10[i].on = 1;
        fn_8005241C(i, on == 0);
        lbl_803C6B10[i].on = on;
    }
}
