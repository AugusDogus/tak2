#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Page {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void SetFrame(int, int, int, int);   // vtable +0x68
};
struct Pad {
    char data[0xe4];
    S32 rumbling;
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void Rumble(int, int, int);   // vtable +0x38
    virtual void StopRumble(int);   // vtable +0x40
};
struct Pads {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual int Connected(int);   // vtable +0x38
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual struct Pad* Get(int);   // vtable +0x58
};
struct Flags { S32 s[2]; int& operator[](int i) { return s[i]; } };
struct Screen { char pad[0x15aec]; Page a[2]; Page b[2]; char pad2[0x4064]; Flags fl; };
struct Hud { char pad[0x148]; Flags fl; };
extern "C" {
extern GP(Hud) gGame;               // HUD
extern GP(Pads) gInput;
}

// Toggle player i's option (rumble): flip the flag, buzz or stop the pad, update both icons and
// copy the flag to the HUD.
extern "C" void fn_8004BBA0(Screen* w, int i) {
    int on = w->fl[i] ^= 1;
    if (on) {
        if (gInput->Connected(i)) {
            gInput->Get(i)->rumbling = 1;
            gInput->Get(i)->Rumble(500, 200, 0);
        }
        w->a[i].SetFrame(0x21, 0, 1, 1);
        w->b[i].SetFrame(0x1f, 0, 1, 1);
    } else {
        if (gInput->Connected(i)) {
            gInput->Get(i)->StopRumble(1);
            gInput->Get(i)->rumbling = on;
        }
        w->a[i].SetFrame(0x22, 0, 1, 1);
        w->b[i].SetFrame(0x20, 0, 1, 1);
    }
    gGame->fl[i] = w->fl[i];
}
