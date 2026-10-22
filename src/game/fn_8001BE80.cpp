#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern S32 lbl_803D5298[];
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
int fn_8005383C(void*, const char*);    // level index by name
extern GP(char) lbl_804055C4;              // controller manager
}

struct Pad { char pad[0x28]; S32 a3, b3, a0, b0, a1, b1, a2, b2; };
struct PadMgr {
    virtual void P0(); virtual void P1(); virtual void P2(); virtual void P3(); virtual void P4();
    virtual void P5();
    virtual int Connected(int);          // +0x38
    virtual void P7(); virtual void P8(); virtual void P9();
    virtual Pad* Get(int);               // +0x58
};
static inline int Pressed(const S32* ab) {
    int r = 0;
    if (!ab[0]) r = ab[1] == 1;
    return r;
}

// Script: 1 if pad 0 is connected and one of its four buttons was just pressed (and input is
// enabled, lbl_803D5298).
extern "C" void fn_8001BE80(char* a, void* b) {
    int r = 0;
    if (((PadMgr*)lbl_804055C4)->Connected(0)) {
        Pad* p = ((PadMgr*)lbl_804055C4)->Get(0);
        int t0, t1, t2, t3;
        t0 = 0; if (!p->a0) t0 = p->b0 == 1;
        if (t0) goto hit;
        t1 = 0; if (!p->a1) t1 = p->b1 == 1;
        if (t1) goto hit;
        t2 = 0; if (!p->a2) t2 = p->b2 == 1;
        if (t2) goto hit;
        t3 = 0; if (!p->a3) t3 = p->b3 == 1;
        if (t3) {
        hit:
            r = 1;
        }
    }
    if (!lbl_803D5298[0]) r = 0;
    fn_802AB564(a, b, r);
}
