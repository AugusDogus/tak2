#include "port/types.h"
struct Page { char d[0x198]; virtual ~Page(); };
extern "C" {
extern GP(Page) lbl_80404EB8;
extern GP(void) lbl_80404EBC;
extern GP(Page) lbl_803C66E8[];
int EffectHandle__Release(void*);                // free icon
}
#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }

// Delete the status pages and icon.
extern "C" void fn_80051C00(void) {
    delete lbl_80404EB8;
    for (int i = 0; i < 7; i++) SAFE_DELETE(lbl_803C66E8[i]);
    lbl_80404EB8 = 0;
    if (lbl_80404EBC) {
        EffectHandle__Release(lbl_80404EBC);
        lbl_80404EBC = 0;
    }
}
