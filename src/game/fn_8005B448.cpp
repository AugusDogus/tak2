#include "port/types.h"
#include "game/vtab.h"
// Front-end widget: data first, vptr at +0x198 (vtable entry offset 8 + 8 * slot).
struct Widget {
    char raw[0x14];
    S32 shown;                                                  // +0x14
    char d18[0x110 - 0x18];
    S32 z;                                                      // +0x110
    char d114[0x198 - 0x114];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS6(n)
    virtual void V378();
    VS5(p)
    virtual void V3a8();
    virtual void V3b0();
    virtual void V3b8();
    virtual void V3c0();
    virtual void V3c8();
    virtual void V3d0();
    virtual void V3d8();
    virtual void V3e0();
};
struct Dialog : Widget {
    S32 open;                                                   // +0x19c
    char d1a0[0x5c80 - 0x1a0];
    char text[0xab04 - 0x5c80];                                 // +0x5c80
    S32 id;                                                     // +0xab04
    S32 xab08;
    int Id() { return id; }
    void SetId(int n) { id = n; }
};
struct ListPage : Widget {
    S32 open;                                                   // +0x19c
    char d1a0[0x1b4 - 0x1a0];
    S32 column;                                                 // +0x1b4
    char d1b8[0x61f28 - 0x276e0 - 0x1b8];
    int Column() { return column; }
};
struct WarpEntry { char d0[0x18]; char name[0x20]; S32 id; };
struct Hud : Widget {
    S32 font;                                                   // +0x19c
    char d1a0[0x6f40 - 0x1a0];
    S32 shop;                                                   // +0x6f40
    char d6f44[0x118b0 - 0x6f44];
    Dialog pauseMenu;                                           // +0x118b0
    Widget banner;                                              // +0x1c3bc
    Dialog options;                                             // +0x1c558
    F32 hold;                                                   // +0x27064
    Widget bar[3];                                              // +0x27068
    char d2753c[0x276e0 - 0x2753c];
    ListPage list;                                              // +0x276e0
    Dialog message;                                             // +0x61f28
    char d6ca34[0x6cd6c - 0x6ca34];
    Widget shade;                                               // +0x6cd6c
    GP(Widget) focus;                                           // +0x6cf08
    char d6cf0c[8];
    S32 ready;                                                  // +0x6cf14
    char d6cf18[0xc];
    S32 warpHeld;                                               // +0x6cf24
    S32 paused;                                                 // +0x6cf28
    char d6cf2c[0x6d884 - 0x6cf2c];
    S32 warpOpen;                                               // +0x6d884
    char d6d888[0x757c8 - 0x6d888];
    GP(GP(WarpEntry)) warps;                                    // +0x757c8
    S32 warpCount;                                              // +0x757cc
    S32 warp;                                                   // +0x757d0
    S32 warpHere;                                               // +0x757d4
    char d757d8[0x8adf0 - 0x757d8];
    F32 repUp, repDown, repRight, repLeft;                      // +0x8adf0
    S32 x8ae00;                                                 // +0x8ae00
};
struct Button { S32 was, now; };
struct Pad {
    Button b[0xe8 / 8];
    int Pressed(int n) { int r = 0; if (!b[n].was) r = b[n].now == 1; return r; }
    VS8(a) VS2(b)
    virtual void SetRumble(int);                                // +0x58
};
struct PadMgr {
    VS6(a)
    virtual int Connected(int);                                 // +0x38
    VS3(b)
    virtual Pad* Get(int);                                      // +0x58
};
struct LevelInfo { char d0[0x20]; U32 flags; char d24[0x10]; };
extern "C" LevelInfo gLevels[];                            // level table
struct Level { S32 x0; S32 id; char d8[8]; U32 players; char d14[0xc]; S32 kind;
    unsigned Flags() { return gLevels[id].flags; } };
struct World { char d0[0x3a0]; GP(Level) level; char d3a4[0x388c - 0x3a4]; GP(Hud) hud; };
struct Heap { char d0[0x4c]; U32 flags; };
struct Save { char d0[0xc0]; S32 owner; char dc4[0xf0 - 0xc4]; S32 split; char df4[0x104 - 0xf4]; S32 cheat;
    char d108[0x15c - 0x108]; char state[0x54a0 - 0x15c]; GP(Heap) heap; };
struct Clock { char d0[0xc]; U32 ms; char d10[0x3c - 0x10]; S32 mode;
    float Step() { return ms * 0.001f; }
    int Mode() { return mode; } };
extern "C" {
extern GP(PadMgr) gInput;
extern S32 lbl_804055C8;
extern GP(char) gSound;
extern GP(World) gWorld;
extern GP(Save) gGame;
extern S32 lbl_804050E8;
extern S32 lbl_80405C50;
extern Clock gTime;               // game clock
extern S32 lbl_8039A58C[8];              // last eight button masks (ring)
extern S32 lbl_8039A56C[8];              // cheat sequence
extern S32 lbl_80404F50;
int StreamQueue__GetStreamError(char*);
int fn_802CE0CC(Widget*);                // dialog open
void fn_802D24E4(Widget*, int tex, int id, int, int, int);
void fn_802D3024(Widget*, float, float);
void CMenuItem_SetColor(Widget*, float, float, float, float);
float GetScreenWidthF(void);                 // screen width
float GetScreenHeightF(void);                 // screen height
void fn_802D3130(Widget*, float, float);
void fn_802CED8C(Widget*, float, float, float, float);
void fn_802CEDB0(Widget*, float, float, float);
float fn_802D405C(Widget*);
void fn_802D8B10(char*, float);
void fn_802CEE10(Widget*, int, int, int, int);
void fn_802CDA1C(Widget*, float, int);
void fn_802CD864(Widget*, int);
void fn_802D31F4(Widget*, int);
void CMenuItem_Draw(Widget*);
void fn_802D259C(Widget*);
void fn_800682D0(World*, int, int, int);
char* fn_8004F378(int);
void BaseMenu_SetMessage(Widget*, char*);
void BaseMenu_Transition(Widget*, float, int);
void fn_8003CD30(int);
void fn_802D3010(Widget*, F32*, F32*); // out a2=1 a3=1
int fn_8003D4A0(int);
int fn_8003D5C8(int);
int fn_8003CD40(int);
int fn_8003CDCC(int);
int fn_8003CE3C(int);
int fn_8003CEC8(int);
int fn_8003CF38(int);
int fn_8003CFC4(int);
int fn_8003D034(int);
int fn_8003D0C0(int);
int fn_8003D130(int);
int fn_8003D1BC(int);
int fn_8003D274(int);
void fn_8003CD24(int);
int fn_80063098(ListPage*);
int fn_80062A14(ListPage*);
void fn_800636C8(ListPage*);
void fn_8006340C(ListPage*);
void fn_80063500(ListPage*);
void fn_800635DC(ListPage*);
void fn_80063650(ListPage*);
void fn_80063924(ListPage*);
void fn_800637C0(ListPage*);
void fn_8006871C(World*, int);
void fn_8025B510(char*, int);
int fn_80299860(int);
int fn_80299838(int);
int fn_802CF198(Widget*);
void fn_802CF1E4(Widget*, int);
void fn_801AB17C(Pad*);
int Sfx_Play2D(const char*, float, int, float);
void fn_80054A80(char*, int, char*, int);
void fn_8005ED7C(Hud*);
void fn_8005E49C(Hud*, int);
}
#define SAVE gGame
#define WORLD gWorld
#define PADS gInput
// Push a button mask into the ring; when the last eight follow the sequence, toggle the cheat.
static inline void Cheat(int m)
{
    lbl_8039A58C[lbl_80404F50 % 8] = m;
    lbl_80404F50++;
    for (int k = 0; k <= 7; k++) {
        if (!(lbl_8039A56C[k] & lbl_8039A58C[(k + lbl_80404F50) % 8])) break;
        if (k == 7) SAVE->cheat ^= 1;
    }
}

static inline Pad* GetPad(int i) { return PADS->Connected(i) ? PADS->Get(i) : 0; }
// key repeat: act on press (timer 1 s), then every 0.15 s while held and `ok`
#define REPEAT(press, held, act, T, ok)                         \
    if (press(i)) {                                             \
        act(&s->list);                                          \
        s->T = 1.0f;                                            \
    } else if (!(s->T <= 0.0f)) {                               \
        if ((ok) && held(i)) {                                  \
            s->T -= gTime.Step();                        \
            if (!(s->T > 0.0f)) {                               \
                act(&s->list);                                  \
                s->T = 0.15f;                                   \
            }                                                   \
        } else {                                                \
            s->T = 0.0f;                                        \
        }                                                       \
    }

// Pause/menu input: the "controller removed" dialog (id -1234: opened with the message for the
// missing device, rumble off; closed when all are back), the shade while it is up, then per pad:
// the list page (select / cancel, four auto-repeating directions), the pause toggle, the pause and
// options menus (cheat sequence on the pause menu), the focused widget, and the warp box.
extern "C" void fn_8005B448(Hud* s)
{
    int a = StreamQueue__GetStreamError(gSound);
    int b = StreamQueue__GetStreamError(gSound + 0xcc);
    int c = lbl_804055C8;
    Pad* rp = PADS->Get(0);
    if (a || b || c) {
        if (!fn_802CE0CC(&s->message)) {
            fn_802D24E4(&s->message, s->font, 9, 0, 1, 1);
            fn_802D3024(&s->message, 0.5f, 0.5f);
            CMenuItem_SetColor(&s->message, 0.0f, 0.0f, 0.0f, 0.0f);
            float w = GetScreenWidthF() * 0.7f;
            fn_802D3130(&s->message, w, GetScreenHeightF() * 0.575f);
            fn_802CED8C(&s->message, 1.0f, 0.75f, 0.3f, 1.0f);
            fn_802CEDB0(&s->message, 32.0f, -4.0f, 0.5f);
            fn_802D8B10(s->message.text, fn_802D405C(&s->message) - 40.0f);
            fn_802CEE10(&s->message, 1, 0xff, 2, 2);
            fn_802CDA1C(&s->message, 0.0f, 0);
            fn_802CD864(&s->message, 1);
            fn_802D31F4(&s->message, 0xfe00);
            s->message.SetId(-1234);
            CMenuItem_Draw(&s->message);
            lbl_80405C50 = gTime.mode;
            if (lbl_80405C50) fn_800682D0(WORLD, 1, 0, 0);
            rp->SetRumble(0);
        }
        if (a) BaseMenu_SetMessage(&s->message, fn_8004F378(a));
        else if (b) BaseMenu_SetMessage(&s->message, fn_8004F378(b));
        else if (c) BaseMenu_SetMessage(&s->message, fn_8004F378(c));
    } else if (fn_802CE0CC(&s->message) && s->message.Id() == -1234) {
        BaseMenu_Transition(&s->message, 0.0f, 0);
        rp->SetRumble(1);
        if (lbl_80405C50) fn_800682D0(WORLD, 0, 0, 0);
    }
    if (fn_802CE0CC(&s->message) && s->message.Id() == -5678) fn_8003CD30(0);
    else fn_8003CD30(1);
    if (fn_802CE0CC(&s->message) && s->message.Id() == -1234) {
        if (!s->shade.shown) {
            fn_802D24E4(&s->shade, s->font, 0x12345678, 0, 1, 1);
            float w = GetScreenWidthF();
            fn_802D3130(&s->shade, w, GetScreenHeightF());
            CMenuItem_SetColor(&s->shade, 0.0f, 0.0f, 0.0f, 1.0f);
            fn_802D31F4(&s->shade, s->message.z - 1);
            CMenuItem_Draw(&s->shade);
        }
    } else if (s->shade.shown) {
        fn_802D259C(&s->shade);
    }
    GetScreenHeightF();
    F32 x, y;
    fn_802D3010(&s->bar[0], &x, &y);
    fn_802D3010(&s->bar[1], &x, &y);
    fn_802D3010(&s->bar[2], &x, &y);
    int n1 = 1;
    if ((WORLD->level->Flags() & 0x80) && WORLD->level->id != 0x2a && SAVE->split) n1 = 2;
    int n2 = 1;
    if ((WORLD->level->Flags() & 0x80) && SAVE->split) n2 = 2;
    if (s->x8ae00 != -1) n1 = 0;
    for (int i = 0; i < n1; i++) {
        Pad* pd = GetPad(i);
        if (!pd) continue;
        int pause = fn_8003D4A0(i);
        fn_8003D5C8(i);
        if (!(WORLD->level->Flags() & 0x80) && pd->Pressed(15) && WORLD->level->kind == 7 && !s->paused) {
            if (!s->ready) s->hold = 3.0f;
            s->V3c8();
        }
        if (fn_80063098(&s->list) && (n2 != 2 || SAVE->owner == i)) {
            if (pd->Pressed(8)) {
                if (fn_80062A14(&s->list)) {
                    fn_8006871C(WORLD, 0);
                    fn_8025B510(gSound, 0);
                    WORLD->hud->paused = 1;
                    WORLD->hud->V3b0();
                } else {
                    fn_800636C8(&s->list);
                }
            } else {
                REPEAT(fn_8003CD40, fn_8003CDCC, fn_8006340C, repUp, s->list.Column())
                REPEAT(fn_8003CE3C, fn_8003CEC8, fn_80063500, repDown, s->list.Column())
                REPEAT(fn_8003CF38, fn_8003CFC4, fn_800635DC, repLeft, !s->list.Column())
                REPEAT(fn_8003D034, fn_8003D0C0, fn_80063650, repRight, !s->list.Column())
                if (pd->Pressed(6)) fn_80063924(&s->list);
                if (pd->Pressed(7)) fn_800637C0(&s->list);
            }
        }
        // pause button
        if (pause && WORLD->level->kind == 7 && !s->paused && !lbl_804050E8 && WORLD->level->id != 0x2a &&
            !fn_80299860(0) && !fn_80299838(0)) {
            fn_8003CD24(0);
            if (fn_802CE0CC(&s->pauseMenu)) {
                s->paused = 0;
                fn_800682D0(WORLD, 0, 0, 1);
            } else if (!s->paused) {
                if (!(SAVE->heap->flags & 0x8000)) {
                    s->V378();
                    fn_800682D0(WORLD, 1, 1, 1);
                }
            } else if (fn_802CE0CC(&s->options)) {
                fn_802CF1E4(&s->options, fn_802CF198(&s->options));
            }
        } else if (fn_802CE0CC(&s->pauseMenu) || fn_802CE0CC(&s->options)) {
            Dialog* act = &s->pauseMenu;
            if (fn_802CE0CC(&s->options)) act = &s->options;
            if (n2 == 2 && SAVE->owner != i) continue;
            if (pause && fn_802CE0CC(&s->pauseMenu)) {
                s->paused = 0;
                SAVE->owner = -1;
                fn_800682D0(WORLD, 0, 0, 1);
                for (unsigned j = 0; j < WORLD->level->players; j++) fn_801AB17C(PADS->Get(j));
            } else if (fn_8003D1BC(i)) {
                act->V3d8();
            }
            if (fn_8003CD40(i)) {
                Sfx_Play2D("menu_up", 1.0f, 0, 2.0f);
                act->V3b0();
            }
            if (fn_8003CE3C(i)) {
                Sfx_Play2D("menu_down", 1.0f, 0, 0.0f);
                act->V3b8();
            }
            if (fn_8003CF38(i)) act->V3c0();
            if (fn_8003D034(i)) act->V3c8();
            if (fn_802CE0CC(&s->pauseMenu) && WORLD->level->kind == 7 && !gTime.Mode()) {
                int m = 0;
                if (pd->Pressed(4)) m = 1;
                if (pd->Pressed(2)) m |= 2;
                if (pd->Pressed(1)) m |= 4;
                if (pd->Pressed(3)) m |= 8;
                if (pd->Pressed(8)) m |= 0x10;
                if (pd->Pressed(6)) m |= 0x20;
                if (pd->Pressed(5)) m |= 0x40;
                if (pd->Pressed(7)) m |= 0x80;
                if (pd->Pressed(14)) m |= 0x100;
                if (pd->Pressed(13)) m |= 0x200;
                if (m) Cheat(m);
            }
            fn_8003D5C8(i);
            if (fn_8003D130(i)) act->V3d0();
        } else if (s->shop) {
            if (fn_8003D130(i)) {
                s->V3a8();
                fn_800682D0(WORLD, 0, 0, 1);
            }
        } else if (s->focus) {
            if (fn_8003CD40(i)) s->focus->V3a8();
            if (fn_8003CE3C(i)) s->focus->V3b0();
            if (fn_8003CF38(i)) s->focus->V3b8();
            if (fn_8003D034(i)) s->focus->V3c0();
            if (fn_8003D130(i)) s->focus->V3c8();
            if (fn_8003D1BC(i)) s->focus->V3d0();
            if (fn_8003D4A0(i)) s->focus->V3d8();
            if (fn_8003D5C8(i)) s->focus->V3e0();
        } else if (fn_802CE0CC(&s->message) && s->message.Id() == -5677) {
            Dialog* d = &s->message;
            if (fn_8003D130(i)) d->V3d0();
        } else if (s->warpOpen) {
            if (fn_8003D130(i)) {
                if (s->warps) fn_80054A80(SAVE->state, s->warps[s->warp]->id, s->warps[s->warp]->name, 2);
                fn_8005ED7C(s);
            } else if (fn_8003CD40(i) || fn_8003CF38(i)) {
                s->warp--;
                if (s->warp < 0) s->warp = s->warpCount - 1;
                fn_8005E49C(s, s->warpHere);
            } else if (fn_8003CE3C(i) || fn_8003D034(i)) {
                s->warp++;
                if (s->warp >= s->warpCount) s->warp = 0;
                fn_8005E49C(s, s->warpHere);
            } else if (fn_8003D1BC(i)) {
                s->warpHeld = 1;
            } else if (s->warpHeld && !fn_8003D274(i)) {
                fn_8005ED7C(s);
            }
        }
    }
}
