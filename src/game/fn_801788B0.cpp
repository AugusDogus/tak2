#include "port/types.h"
extern "C" S32 lbl_803A36BC[];
extern "C" int fn_80119BE8(char*, int);
struct Hit { S32 id; S32 state; };
struct Hist {
    char pad[0x60];
    S32 n;
    Hit ring[32];
    void Press(int b) {
        ring[n].id = b;
        ring[n].state = 1;
        if (++n > 0x1f) n = 0;
    }
};
extern "C" void fn_801788B0(Hist* p, char* a) {
    for (int i = 0; i < 32; i++) { p->ring[i].id = 0x14; p->ring[i].state = 0; }
    p->n = 0;
    if (!a) return;
    for (int i = 0; lbl_803A36BC[i] != 0x14; i++) {
        int b = lbl_803A36BC[i];
        if (fn_80119BE8(a, b)) p->Press(b);
    }
}
