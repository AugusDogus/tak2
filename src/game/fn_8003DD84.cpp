#include "port/types.h"
#include "game/vtab.h"
// Button of a pad: previous and current state.
struct Button { S32 prev, cur; };
struct Pad {
    Button button[15];
    int Pressed(int i) { int r = 0; if (button[i].prev == 0) r = button[i].cur == 1; return r; }
};
struct Pads {
    VS4(a) VS2(b)
    virtual int HasPad(int player);      // vtable +0x38
    VS2(c) VS1(d)
    virtual Pad* State(int player);      // vtable +0x58
};
struct Hud { char pad0[0x8ae00]; S32 f8ae00; };
struct Game { char pad0[0x388c]; GP(Hud) hud; };
struct FrontEnd {
    char pad0[0xac];
    S32 screen;       // 0xac
    char padb0[0x4];
    S32 cheat[3];     // 0xb4
};
// Menu screen: the input callbacks used below.
struct Screen {
    char pad0[0x8];
    VS8(a) VS2(b) VS1(c)
    virtual void OnStickUp();      // vtable +0x60
    virtual void OnStickDown();    // vtable +0x68
    virtual void OnStickLeft();    // vtable +0x70
    virtual void OnStickRight();   // vtable +0x78
    virtual void On40();           // vtable +0x80
    virtual void On38();           // vtable +0x88
    virtual void On28();           // vtable +0x90
    virtual void On30();           // vtable +0x98
    virtual void On68();           // vtable +0xa0
    virtual void On70();           // vtable +0xa8
};
struct MenuScreen : Screen {
    S32 delay;                // 0xc
    char pad10[0x344cc];
    S32 player;               // 0x344dc
    S32 numPlayers;           // 0x344e0
};
extern "C" {
extern GP(Game) gWorld;
extern GP(FrontEnd) gGame;
extern GP(Pads) gInput;
extern S32 lbl_80405C38;
extern S32 lbl_80404E8C;                 // number of inputs recorded
extern S32 lbl_8039115C[8];              // ring of the last 8 input masks
extern S32 lbl_803910FC[8], lbl_8039111C[8], lbl_8039113C[8];   // cheat input sequences
int Sfx_Play2D(const char*, float, int, float);   // play a sound
int fn_8003CD40(int);
int fn_8003CE3C(int);
int fn_8003CF38(int);
int fn_8003D034(int);
}

// Menu screen update: counts down the delay, then reads every active pad, records its button
// edges in the input ring (cheat codes) and dispatches the edges to the screen callbacks.
extern "C" void fn_8003DD84(MenuScreen* p) {
    if (p->delay > 0) {
        p->delay--;
        return;
    }
    if (lbl_80405C38 == 0) {
        if (gWorld->hud->f8ae00 != -1) return;
        for (int i = 0; i < p->numPlayers; i++) {
            if (!gInput->HasPad(i)) continue;
            p->player = i;
            Pad* s = gInput->State(i);
            if (!s) continue;
            int mask = 0;
            if (gGame->screen == 0) {
                if (s->Pressed(8)) mask |= 1;
                if (s->Pressed(5)) mask |= 2;
                if (s->Pressed(7)) mask |= 4;
                if (s->Pressed(9)) mask |= 8;
                if (s->Pressed(10)) mask |= 0x10;
                if (mask) {
                    int j;
                    lbl_8039115C[lbl_80404E8C % 8] = mask;
                    lbl_80404E8C++;
                    for (j = 0; j <= 7 && (lbl_803910FC[j] & lbl_8039115C[(j + lbl_80404E8C) % 8]); j++) {
                        if (j == 7) {
                            Sfx_Play2D("menu_entry", 1.0f, 0, 0.0f);
                            gGame->cheat[0] = 1;
                        }
                    }
                    for (j = 0; j <= 7 && (lbl_8039111C[j] & lbl_8039115C[(j + lbl_80404E8C) % 8]); j++) {
                        if (j == 7) {
                            Sfx_Play2D("menu_entry", 1.0f, 0, 0.0f);
                            gGame->cheat[1] = 1;
                        }
                    }
                    for (j = 0; j <= 7 && (lbl_8039113C[j] & lbl_8039115C[(j + lbl_80404E8C) % 8]); j++) {
                        if (j == 7) {
                            Sfx_Play2D("menu_entry", 1.0f, 0, 0.0f);
                            gGame->cheat[2] = 1;
                        }
                    }
                }
            }
            if (fn_8003CD40(i)) p->OnStickUp();
            if (fn_8003CE3C(i)) p->OnStickDown();
            if (fn_8003CF38(i)) p->OnStickLeft();
            if (fn_8003D034(i)) p->OnStickRight();
            if (s->Pressed(8)) p->On40();
            if (s->Pressed(6)) p->On30();
            if (s->Pressed(5)) p->On28();
            if (s->Pressed(7)) p->On38();
            if (s->Pressed(13)) p->On68();
            if (s->Pressed(14)) p->On70();
        }
    } else {
        p->On30();
    }
}
