#include "port/types.h"
struct Page {
    char data[0x198];
    virtual ~Page();   // vtable +0x8
};
extern "C" {
extern GP(Page) lbl_803C6B58[];
extern S32 lbl_803C6B60[];
}

// Delete the extra page if it is in use.
extern "C" void fn_80052810(void) {
    GP(Page)* pp = lbl_803C6B58;
    if (lbl_803C6B60[0] && *pp) {
        delete *pp;
        *pp = 0;
    }
    lbl_803C6B60[0] = 0;
}
