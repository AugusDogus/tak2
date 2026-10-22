#include "port/types.h"
// Widget (vptr +0x198).
struct Widget {
    S32 x0;
    GP(struct Widget) children;            // +0x04
    GP(struct Widget) next;                // +0x08 sibling
    char pad0c[0x44];
    S32 x50;
    char pad54[0xc];
    S32 x60;
    char pad64[0xb0];
    S32 x114;
    char pad118[0x70];
    GP(struct Widget) updNext;             // +0x188
    S32 x18c;
    S32 queued;                         // +0x190
    S32 x194;
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void Update();   // +0x40
};
extern "C" Widget* lbl_80406380;         // update queue head
extern "C" Widget* lbl_80406384;         // update queue tail
extern "C" int lbl_803A96D8[16];         // per-frame history
// Run the queued widget updates and clear the queue; shift the history.
extern "C" void fn_802D2420(void)
{
    Widget* w = lbl_80406380;
    for (int i = 15; i > 0; i--) lbl_803A96D8[i] = lbl_803A96D8[i - 1];
    for (; w; w = w->updNext) {
        w->queued = 0;
        w->Update();
    }
    lbl_803A96D8[0] = 0;
    lbl_80406380 = 0;
    lbl_80406384 = 0;
}
