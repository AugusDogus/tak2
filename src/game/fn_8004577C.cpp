#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct PadState {
    char pad[0x40];
    S32 held;                       // +0x40
    S32 count;                      // +0x44
    int Pressed() {
        int r = 0;
        if (!held) r = count == 1;
        return r;
    }
};
struct SaveTable {
    char pad[0x60];
    S32 empty[3];                   // +0x60
    int Empty(int i) { return empty[i]; }
};
struct Hud { char pad[0x54a4]; GP(SaveTable) saves; };
struct Menu {
    char pad[0xc8f4];
    char list[0xab0c];              // +0xc8f4
    char page[0xacf8];              // +0x17400
    char slots[0x196b8];            // +0x220f8 (part of the page)
    char confirm[0x5c80];           // +0x3b7b0
    char question[0x1ec];           // +0x41430 (part of the confirm panel)
    char buttons[0x5030];           // +0x4161c
    S32 cardStatus;                 // +0x4664c
};
extern "C" {
// gptr=gGame
extern char* gInput;               // pad manager
extern char* gGfx;               // memory card manager
extern GP(Hud) gGame;               // front-end state (+0x54a4: save slot table)
int fn_802CE0CC(char*);                  // widget is active/hovered
int fn_802CF198(char*);                  // current entry of a list widget
int fn_8003CD40(int); int fn_8003CE3C(int); int fn_8003CF38(int); int fn_8003D034(int);
int fn_8003D130(int); int fn_8003D1BC(int);   // pad button edges
int Sfx_Play2D(const char*, float, int, float);   // play a sound
void BaseMenu_Transition(char*, float, int);
char* fn_802CE570(char*);                // texture bank of a widget
void fn_802D24E4(char*, char*, int, int, int, int);
char* CMenuItem_Printf(const char*, ...);     // format a string
void BaseMenu_SetMessage(char*, char*);
float fn_802D405C(char*);
void fn_802D8B10(char*, float);
void fn_802CEDB0(char*, float, float, float);
void fn_802CEE10(char*, int, int, int, int);
void fn_802CED8C(char*, float, float, float, float);
void fn_802CDFF0(char*, char*);
void fn_802CE024(char*, float, float, float, float);
void fn_802CE048(char*, float, float, float);
void fn_802CE0A8(char*, int, int, int, int);
void fn_802CED3C(char*, float, float, float);
void CMenuItem_SetColor(char*, float, float, float, float);
void BaseMenu_AddItem(char*, const char*, int);
void fn_802CF0E8(char*, int);
void fn_802CF558(char*, int);
void fn_802CDA1C(char*, float, int);
void fn_802CD864(char*, int);
void fn_802D31F4(char*, int);
void fn_802CEAD4(char*, int);
void fn_802CF0D8(char*, void (*)(void), void*);
void fn_802CEE34(char*, float, float, float, float);
void fn_802C8A1C(char*, int, const char*, void*, int);
void fn_802C8BDC(char*, float, float, float);
void fn_800463DC(void);                  // confirm-panel callback
}

// Pad manager (vptr at +0): entry +0x38 Active(i), +0x58 State(i). Memory card manager (vptr at +0xc): entry +0x40 Status().
// Menu widget (vptr at +0x198): entries 0x3b0..0x3d8 are the pad button handlers, 0x468 refreshes, 0x4a8 handles a command.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(char*, o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(char*, o, vo), (d) + 4)
#define PAN(o, d) VFN(void, (char*), o, 0x198, d)(VTHIS(o, 0x198, d))
#define CMD(o, id) VFN(void, (char*, int), o, 0x198, 0x4a8)(VTHIS(o, 0x198, 0x4a8), id)

static inline PadState* GetPad(int i) {
    if (VFN(int, (char*, int), gInput, 0, 0x38)(VTHIS(gInput, 0, 0x38), i))
        return VFN(PadState*, (char*, int), gInput, 0, 0x58)(VTHIS(gInput, 0, 0x58), i);
    return 0;
}

// Memory card screen update: the active widget (list, slot panel or confirm panel) gets the pad
// presses; confirming a slot builds the confirm panel; the card status change cancels/refreshes.
extern "C" void fn_8004577C(Menu* p) {
    PadState* pad = GetPad(0);
    if (!pad) return;
    char* sel = 0;
    if (fn_802CE0CC(p->list)) sel = p->list;
    char* page = p->page;
    if (fn_802CE0CC(page)) sel = p->slots;
    char* confirm = p->confirm;
    if (fn_802CE0CC(confirm)) sel = confirm;
    if (!sel) return;
    int old = fn_802CF198(p->slots);
    if (fn_8003CD40(0)) {
        Sfx_Play2D("menu_up", 1.0f, 0, 2.0f);
        PAN(sel, 0x3b0);
    }
    if (fn_8003CE3C(0)) {
        Sfx_Play2D("menu_down", 1.0f, 0, 2.0f);
        PAN(sel, 0x3b8);
    }
    if (fn_8003CF38(0)) PAN(sel, 0x3c0);
    if (fn_8003D034(0)) PAN(sel, 0x3c8);
    if (fn_8003D130(0)) PAN(sel, 0x3d0);
    if (fn_8003D1BC(0)) {
        PAN(sel, 0x3d8);
        return;
    }
    if (sel == p->slots && pad->Pressed()) {
        int k = fn_802CF198(sel) - 0x210;
        if (!gGame->saves->Empty(k) && k <= 2) {
            BaseMenu_Transition(page, 0.2f, 0);
            fn_802D24E4(confirm, fn_802CE570(page), 9, 0, 1, 1);
            BaseMenu_SetMessage(confirm, CMenuItem_Printf("Do you really want to delete Game %d?", k + 1));
            fn_802D8B10(p->question, fn_802D405C(confirm) * 0.8f);
            fn_802CEDB0(confirm, 32.0f, -4.0f, 0.5f);
            fn_802CEE10(confirm, 1, 0xff, 2, 2);
            fn_802CED8C(confirm, 1.0f, 0.75f, 0.3f, 1.0f);
            fn_802CDFF0(confirm, CMenuItem_Printf("Delete Game %d", k + 1));
            fn_802CE024(confirm, 0.82f, 0.48f, 0.14f, 1.0f);
            fn_802CE048(confirm, 48.0f, -4.0f, 0.5f);
            fn_802CE0A8(confirm, 1, 0xff, 2, 2);
            fn_802CED3C(confirm, 48.0f, -4.0f, 0.0f);
            CMenuItem_SetColor(confirm, 0.0f, 0.0f, 0.0f, 0.0f);
            BaseMenu_AddItem(confirm, "Yes", 0x206);
            BaseMenu_AddItem(confirm, "No", 0x207);
            fn_802CF0E8(confirm, 0x207);
            fn_802CF558(confirm, 1);
            fn_802CDA1C(confirm, 0.75f, 0);
            fn_802CD864(confirm, 1);
            fn_802D31F4(confirm, 0xf000);
            fn_802CEAD4(confirm, 0x207);
            fn_802CF0D8(confirm, fn_800463DC, p);
            fn_802CEE34(confirm, 8.0f, 8.0f, 0.0f, 48.0f);
            fn_802C8A1C(p->buttons, 0, "Move", fn_802CE570(page), 0x12);
            fn_802C8A1C(p->buttons, 1, "Select", fn_802CE570(page), 0x17);
            fn_802C8A1C(p->buttons, 2, "Cancel", fn_802CE570(page), 0x18);
            fn_802C8BDC(p->buttons, 32.0f, -4.0f, 0.0f);
        }
    }
    int st = VFN(int, (char*), gGfx, 0xc, 0x40)(VTHIS(gGfx, 0xc, 0x40));
    if (st == 1 && p->cardStatus == 0) {
        if (sel == p->slots || sel == p->list) {
            CMD(sel, 0x201);
        } else if (sel == p->confirm) {
            CMD(sel, 0x207);
            CMD(sel, 0x201);
        }
    }
    p->cardStatus = st;
    if (old != fn_802CF198(p->slots)) PAN(p, 0x468);
    if (fn_8003D130(0)) PAN(sel, 0x3d0);
}
