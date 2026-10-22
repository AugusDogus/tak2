#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ctl {
    char data[0xe8];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual int Pressed();   // vtable +0x20
};
struct Pad {
    char pad[0x40];
    S32 x40, x44;
    int Ready() { return !x40 && x44 == 1; }
};
struct Pads {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void Assign(int, unsigned int);   // vtable +0x28
    virtual void s5();
    virtual int Connected(int);   // vtable +0x38
    virtual int Busy(unsigned int);   // vtable +0x40
    virtual void s8();
    virtual unsigned int Count();   // vtable +0x50
    virtual struct Pad* Get(int);   // vtable +0x58
    virtual struct Ctl* Controller(unsigned int);   // vtable +0x60
};
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern GP(char) lbl_80404F64;              // game globals
extern GP(Pads) lbl_804055C4;
int fn_801AB198(Ctl*);
void fn_8006A5AC(void*);
}

// Pause check: give unassigned players a free controller that is pressing a button, then
// report whether any player's pad wants the menu.
extern "C" int fn_8004E740(void) {
    if (F(int, F(char*, lbl_80404F64, 0x388c), 0x8ae00) != -1) return 0;
    for (int i = 0; i < F(int, lbl_80404EDC, 0xf0) + 1; i++) {
        if (!lbl_804055C4->Connected(i)) {
            int found = 0;
            for (unsigned int j = 0; j < lbl_804055C4->Count(); j++) {
                if (!lbl_804055C4->Busy(j)) {
                    Ctl* c = lbl_804055C4->Controller(j);
                    if (c->Pressed() && fn_801AB198(c)) {
                        lbl_804055C4->Assign(i, j);
                        found = 1;
                        fn_8006A5AC(lbl_80404F64);
                        break;
                    }
                }
            }
            if (!found) continue;
        }
        Pad* p = lbl_804055C4->Get(i);
        if (p && p->Ready()) return 1;
    }
    return 0;
}
