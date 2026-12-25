#include "port/types.h"
#include "game/vtab.h"
struct G { char pad[8]; VS1(a) virtual void S1(); virtual void S2(int, int, int, int); };
struct O {
    char pad[0x58];
    S32 i58, i5c;
    char pad2[0x74 - 0x60];
    S32 i74;
    char pad3[4];
    S32 i7c, i80, i84;
    GP(char) p88;
    S32 i8c, i90;
};
extern "C" {
extern GP(G) lbl_80405914;
extern GP(char) lbl_80405918;
void* memcpy(void*, const void*, ...);
void fn_802C6488(O*);
}
extern "C" void DebugWindow__Show(O* o) {
    if (o->i74 && o->i84) {
        if (lbl_80405914) lbl_80405914->S1();
        char* dst = lbl_80405918 + (o->i58 << 1) + o->i5c * 0xa0;
        char* src = o->p88;
        for (int i = 0; i < o->i90; i++) {
            memcpy(dst, src, o->i8c);
            dst += 0xa0;
            src += o->i8c;
        }
        o->i80 = 0xa0;
        o->i84 = 0;
        o->i7c = (int)lbl_80405918;
        fn_802C6488(o);
        if (lbl_80405914) lbl_80405914->S2(0, 0, 0x4f, 0x2a);
    }
}
