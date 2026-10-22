#include "port/types.h"
#include "game/vtab.h"
extern "C" const float lbl_80381B44[];
struct W {
    char d[0x28];
    virtual void s0(int a);
    VS1(f0)
    virtual void s2(int a);
    VS3(f1)
    virtual void s6(float f);
};
struct O { char pad[0x50]; S32 c50; char pad2[0x2c]; GP(W) w80; char pad3[0x10]; GFN(void, f94, (void*)); GP(void) p98; };   // f94: a guest function pointer (4-byte cell)
extern "C" void fn_80261038(O* o) {
    if (o->w80) {
        if (o->f94) {
            o->f94(o->p98);
            o->f94 = (void (*)(void*))0;
        }
        o->w80->s6(lbl_80381B44[0]);
        o->w80->s2(0);
        if (o->w80) o->w80->s0(3);
        o->w80 = 0;
    }
    o->c50 = 2;
}
