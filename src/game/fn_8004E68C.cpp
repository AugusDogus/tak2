#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Menu {
    char pad[0x20];
    S32 x20, x24;
    S32 list[18];
    S32 count, sel, x78, x7c, x80, x84, x88, x8c, x90, x94;
    char pad2[0xc0 - 0x98];
    F32 xc0;
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11();
    virtual void Refresh();   // vtable +0x68
};
struct Hud { char pad[0xb0]; S32 level; char pad2[0xf0 - 0xb4]; S32 xf0, xf4, xf8; };
extern "C" {
extern GP(Hud) lbl_80404EDC;               // HUD
extern S32 lbl_80405C38;
extern F32 lbl_80405C34;
extern const F32 lbl_8034E1F4[];
extern const F32 lbl_8034E1F8[];
}

// Reset the extras menu.
extern "C" void fn_8004E68C(Menu* m) {
    lbl_80405C38 = 0;
    lbl_80405C34 = lbl_8034E1F4[0];
    m->x7c = 3;
    m->x8c = 0;
    m->x90 = 0;
    m->x94 = 0;
    m->x84 = 1;
    lbl_80404EDC->xf0 = 0;
    m->sel = 0;
    m->x7c = 5;
    lbl_80404EDC->level = m->list[m->sel];
    m->x20 = 0;
    lbl_80404EDC->xf4 = 0;
    m->x24 = 4;
    lbl_80404EDC->xf8 = 5;
    m->x80 = 0;
    m->x78 = 1;
    m->xc0 = lbl_8034E1F8[0];
    m->Refresh();
}
