#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Slots { S32 s[3]; int& operator[](int i) { return s[i]; } };
struct Panel { char pad[0x48]; S32 cur; char pad2[0x10]; S32 busy; Slots slot; };
extern "C" {
extern GP(char) gGame;              // HUD
extern GP(char) gSound;
extern S32 lbl_80404E94;
extern char lbl_8034D118[];             // "Yes"
extern char lbl_8034D11C[];             // "No"
extern char lbl_8034CC14[];             // "Move"
extern char lbl_8034CC1C[];             // "Select"
extern char lbl_8034CC24[];             // "Cancel"
int SaveGame__FindLastValidSlot(void*);
void BaseMenu_Transition(void*, float, int);
int fn_802CF198(void*);
void* fn_802CE570(void*);               // page resource
void fn_802D24E4(void*, void*, int, int, int, int);
const char* CMenuItem_Printf(const char*, ...);   // format into a static buffer
void BaseMenu_SetMessage(void*, const char*);   // dialog text
void fn_802CEDB0(void*, float, float, float);
void fn_802CDFF0(void*, const char*);   // dialog title
void BaseMenu_AddItem(void*, const char*, int);   // add button
float GetScreenWidthF(void);                // screen width
float GetScreenHeightF(void);                // screen height
void fn_802D3130(void*, float, float);
void fn_802CED8C(void*, float, float, float, float);
void fn_802CEE10(void*, int, int, int, int);
void fn_802CF558(void*, int);
float fn_802D405C(void*);
void fn_802D8B10(void*, float);
void fn_802CE024(void*, float, float, float, float);
void fn_802CE048(void*, float, float, float);
void fn_802CE0A8(void*, int, int, int, int);
void fn_802CED3C(void*, float, float, float);
void CMenuItem_SetColor(void*, float, float, float, float);   // colour
void fn_802CF0E8(void*, int);
void fn_802CDA1C(void*, float, int);
void fn_802CD864(void*, int);
void fn_802CEAD4(void*, int);
void fn_802CF0D8(void*, void (*)(void), void*);   // result callback
void fn_800463DC(void);
void fn_802CEE34(void*, float, float, float, float);
void fn_802C8A1C(void*, int, const char*, void*, int);   // button hint
void fn_802C8BDC(void*, float, float, float);
int fn_802602B8(void*, float);
void StreamQueue__Kill(void*);
}

// Build the "save over / save in Game N?" confirmation dialog (+0x3b7b0) for the selected slot.
extern "C" void fn_80048440(char* p) {
    Panel* pn = F(Panel*, gGame, 0x54a4);
    lbl_80404E94 = 0;
    int slot = pn->cur;
    SaveGame__FindLastValidSlot(pn);
    BaseMenu_Transition(p + 0x17400, 0.2f, 0);
    if (F(Panel*, gGame, 0x54a4)->busy) fn_802CF198(p + 0x220f8);
    if (!F(Panel*, gGame, 0x54a4)->slot[slot]) {
        fn_802D24E4(p + 0x3b7b0, fn_802CE570(p + 0x17400), 9, 0, 1, 1);
        BaseMenu_SetMessage(p + 0x3b7b0, CMenuItem_Printf("Do you really want to save over Game %d?", slot + 1));
        fn_802CEDB0(p + 0x3b7b0, 32.0f, -4.0f, 0.5f);
        fn_802CDFF0(p + 0x3b7b0, CMenuItem_Printf("Overwrite Game %d?", slot + 1));
        BaseMenu_AddItem(p + 0x3b7b0, lbl_8034D118, 0x208);
        BaseMenu_AddItem(p + 0x3b7b0, lbl_8034D11C, 0x209);
    } else {
        fn_802D24E4(p + 0x3b7b0, fn_802CE570(p + 0x17400), 9, 0, 1, 1);
        BaseMenu_SetMessage(p + 0x3b7b0, CMenuItem_Printf("Do you really want to save in Game %d?", slot + 1));
        fn_802CEDB0(p + 0x3b7b0, 32.0f, -4.0f, 0.5f);
        fn_802CDFF0(p + 0x3b7b0, CMenuItem_Printf("Save in Game %d?", slot + 1));
        BaseMenu_AddItem(p + 0x3b7b0, lbl_8034D118, 0x215);
        BaseMenu_AddItem(p + 0x3b7b0, lbl_8034D11C, 0x209);
    }
    float x = GetScreenWidthF() * 0.7f;
    fn_802D3130(p + 0x3b7b0, x, GetScreenHeightF() * 0.62f);
    fn_802CED8C(p + 0x3b7b0, 1.0f, 0.75f, 0.3f, 1.0f);
    fn_802CEE10(p + 0x3b7b0, 1, 0xff, 2, 2);
    fn_802CF558(p + 0x3b7b0, 1);
    fn_802D8B10(p + 0x41430, fn_802D405C(p + 0x3b7b0) * 0.9f);
    fn_802CE024(p + 0x3b7b0, 0.82f, 0.48f, 0.14f, 1.0f);
    fn_802CE048(p + 0x3b7b0, 48.0f, -4.0f, 0.5f);
    fn_802CE0A8(p + 0x3b7b0, 1, 0xff, 2, 2);
    fn_802CED3C(p + 0x3b7b0, 48.0f, -4.0f, 0.0f);
    CMenuItem_SetColor(p + 0x3b7b0, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802CF0E8(p + 0x3b7b0, 0x209);
    fn_802CDA1C(p + 0x3b7b0, 0.75f, 0);
    fn_802CD864(p + 0x3b7b0, 1);
    fn_802CEAD4(p + 0x3b7b0, 0x209);
    fn_802CF0D8(p + 0x3b7b0, fn_800463DC, p);
    fn_802CEE34(p + 0x3b7b0, 8.0f, 8.0f, 0.0f, 48.0f);
    char* hints = p + 0x4161c;
    fn_802C8A1C(hints, 0, lbl_8034CC14, fn_802CE570(p + 0x17400), 0x12);
    fn_802C8A1C(hints, 1, lbl_8034CC1C, fn_802CE570(p + 0x17400), 0x17);
    fn_802C8A1C(hints, 2, lbl_8034CC24, fn_802CE570(p + 0x17400), 0x18);
    fn_802C8BDC(hints, 32.0f, -4.0f, 0.0f);
    fn_802602B8(gSound + 0xcc, 0.0f);
    StreamQueue__Kill(gSound + 0xcc);
}
