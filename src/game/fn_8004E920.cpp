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
    char pad[0x30];
    S32 x30, x34;
    S32 x38, x3c;
    S32 x40, x44;
    char pad2[0xe4 - 0x48];
    S32 rumbling;
    int Edge30() { return !x30 && x34 == 1; }
    int Edge38() { return !x38 && x3c == 1; }
    int Edge40() { return !x40 && x44 == 1; }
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
    virtual Pad* Get(int);   // vtable +0x58
    virtual Ctl* Controller(unsigned int);   // vtable +0x60
};
struct Menu {
    char pad[0x78];
    S32 x78;
    char pad2[0xc0 - 0x7c];
    F32 idle;
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Left(int);   // vtable +0x30
    virtual void Right(int);   // vtable +0x38
    virtual void Select(int);   // vtable +0x40
    virtual void Back(int);   // vtable +0x48
    virtual void Extra(int);   // vtable +0x50
};
struct Hud { char pad[0xf0]; S32 xf0; char pad2[0x14c - 0xf4]; S32 rumble2; };
struct Timer { S32 a, b, c; U32 ms; };
struct Front {
    char pad[0x61f28];
    char panel[0x6cf28 - 0x61f28];
    S32 x6cf28, x6cf2c, x6cf30;
    char pad2[0x8ae00 - 0x6cf34];
    S32 x8ae00;
};
struct Game { char pad[0x388c]; GP(Front) front; char pad2[0x38f4 - 0x3890]; GP(char) sounds; };
extern "C" {
extern GP(Game) gWorld;              // game globals
extern GP(Hud) gGame;               // HUD (+0xf0: player count - 1)
extern GP(Pads) gInput;              // pad manager
extern Timer gTime;                 // frame timer
extern char lbl_8034E1FC[], gEvents[];
int ts_GetVarInt(char*, int, char*);
int fn_8004E918(void);
int fn_8004E740(void);
void BaseMenu_Transition(void*, float, int);
void fn_800682D0(void*, int, int, int);
void CEventDispatcher_Send(void*, int, int, int, int);
int Controller__HasAnyInput(void*);
int fn_8006A5AC(void*);
int fn_8003CF38(int);
int fn_8003D034(int);
}

// Extras menu tick: finish a pending transition, else hand pad presses to the menu per port.
extern "C" void fn_8004E920(Menu* m) {
    int st = ts_GetVarInt(gWorld->sounds + 0x1c, 3, lbl_8034E1FC);
    if (gWorld->front->x6cf30) {
        if (fn_8004E918()) {
            BaseMenu_Transition(gWorld->front->panel, 0.2f, 0);
            fn_800682D0(gWorld, 0, 0, 1);
            gWorld->front->x6cf30 = 0;
            m->Back(0);
        }
        if (fn_8004E740()) {
            BaseMenu_Transition(gWorld->front->panel, 0.2f, 0);
            fn_800682D0(gWorld, 0, 0, 1);
            gWorld->front->x6cf30 = 0;
            gGame->xf0 = 0;
            CEventDispatcher_Send(gEvents, 0x80157, 0, 0, 0);
        }
        return;
    }
    if (gWorld->front->x6cf28 || gWorld->front->x6cf2c) {
        if (gWorld->front->x6cf2c) gWorld->front->x6cf2c = 0;
        return;
    }
    if (m->x78) return;
    if (gWorld->front->x8ae00 != -1) return;
    for (int i = 0; i < gGame->xf0 + 1; i++) {
        if (!gInput->Connected(i)) {
            if (st != 3) continue;
            int found = 0;
            for (unsigned int j = 0; j < gInput->Count(); j++) {
                if (!gInput->Busy(j)) {
                    Ctl* c = gInput->Controller(j);
                    if (c->Pressed() && Controller__HasAnyInput(c)) {
                        gInput->Assign(i, j);
                        found = 1;
                        fn_8006A5AC(gWorld);
                        if (i == 1) gInput->Get(1)->rumbling = gGame->rumble2;
                        break;
                    }
                }
            }
            if (!found) continue;
        }
        Pad* p = gInput->Get(i);
        if (!p) continue;
        if (i == 1 && st != 3) continue;
        float dt = (float)gTime.ms * 0.001f;
        if (!Controller__HasAnyInput(p)) m->idle += dt;
        else m->idle = 0.0f;
        if (m->idle > 30.0f) {
            CEventDispatcher_Send(gEvents, 0x80145, i, 0, 0);
            m->idle = 0.0f;
        }
        if (fn_8003CF38(i)) m->Left(i);
        else if (fn_8003D034(i)) m->Right(i);
        else if (p->Edge40()) m->Select(i);
        else if (p->Edge30()) m->Back(i);
        else if (p->Edge38()) m->Extra(i);
    }
}
