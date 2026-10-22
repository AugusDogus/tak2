#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Menu { S32 secret[8]; char pad[0x28 - 0x20]; S32 list[18]; S32 count; S32 sel; };
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
int fn_8004E460(int);                   // secret unlocked
int fn_8004E300(int, S32*, S32*);       // level extras available
}

// Extras menu: which secrets are shown, and the list of levels (0x18-0x29) with extras.
extern "C" void fn_8004E5B0(Menu* m) {
    for (int i = 0; i < 8; i++) {
        if (fn_8004E460(i) || F(int, lbl_80404EDC, 0xbc)) m->secret[i] = 1;
        else m->secret[i] = 0;
    }
    m->count = 0;
    for (int lvl = 0x18; lvl <= 0x29; lvl++) {
        if (fn_8004E300(lvl, 0, 0) || F(int, lbl_80404EDC, 0xb8)) {
            m->list[m->count++] = lvl;
            m->sel = 0;
            F(int, lbl_80404EDC, 0xb0) = m->list[m->sel];
        }
    }
}
