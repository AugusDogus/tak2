// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void *fn_802B874C(void*, void*);
void *fn_802B871C();
void *fn_802B8728();
void *fn_802C15D8(void*, void*);
extern GP(void) lbl_804058EC;
}
extern "C" int fn_802BFA8C(void *arg0, void *arg1) {
    void *img = arg1;
    void *x = arg0;
    void *g = lbl_804058EC;
    void *blk;
    void *entry;
    unsigned int bits;
    if (fn_802B874C(arg0, arg1) != 0) {
        fn_802B871C();
        if (x == fn_802B8728()) {
            x = fn_802B871C();
        }
    }
    blk = fn_802C15D8(g, x);
    if (blk == 0) {
        entry = 0;
    } else {
        int d;
        void *f4 = PORT_F(GP(void), blk, 4);
        if (f4 == 0) {
            d = 0;
        } else {
            int id = PORT_F(U16, blk, 0);
            d = (int)((char*)f4 + ((int)x - id) * 168);
        }
        entry = (void*)d;
    }
    PORT_F(GP(void), entry, 0) = PORT_F(GP(void), img, 12);
    bits = (unsigned int)PORT_F(U32, img, 0) & 0x38;
    if (bits == 8 || bits == 40) {
        PORT_F(GP(void), entry, 4) = PORT_F(GP(void), img, 28);
    }
    PORT_F(U16, entry, 162) |= 8;
    return 1;
}
