#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
extern char* gGame;               // save data
struct LevelRow { U32 flags; char p4[0x30]; };
struct LevelTable { char p0[0x20]; LevelRow rows[1]; };
extern LevelTable gLevels;          // level table
extern char lbl_80350968[];              // "End of Level"
extern char lbl_80350978[];              // "Paused"
extern char lbl_80350930[];              // "bossFightRunning"
extern char lbl_8034D7D8[];              // "Continue"
extern char lbl_80350980[];              // "Quit"
extern char lbl_8034DB04[];              // "Save Game"
extern char lbl_8034DFB0[];              // "Control Information"
extern char lbl_8034C6CC[];              // "Options"
extern char lbl_80350988[];              // "Juju Potions"
extern char lbl_8034CC14[];              // "Move"
extern char lbl_8034CC1C[];              // "Select"
extern char lbl_8034CFD4[];              // "Back"
void fn_8005CBE4(void);                  // pause menu item handler
int CPersistentData_GetInt(char*, char*);
int fn_800744A0(int);
void fn_802CEA2C(char*);
void CMenuItem_AddChild(char*, char*);          // add child
void fn_802D24E4(char*, int, int, int, int, int);
void fn_802D3024(char*, float, float);
void fn_802D3130(char*, float, float);
void CMenuItem_SetColor(char*, float, float, float, float);
void fn_802D31F4(char*, int);
void fn_802CDFF0(char*, char*);
void fn_802CE048(char*, float, float, float);
void fn_802CE024(char*, float, float, float, float);
void fn_802D3E30(char*);                 // hide
void fn_802D30C8(char*, float, float);
float fn_802D405C(char*);
void CMenuItem_SetPos(char*, float, float);
void fn_802CD864(char*, int);
void fn_802CED3C(char*, float, float, float);
void fn_802CEC3C(char*, float, float, float, float);
void fn_802CEC54(char*, float, float, float, float);
void BaseMenu_AddItem(char*, char*, int);     // add menu item (text, id)
void fn_802CF558(char*, int);
void fn_802CF6DC(char*, float);
void fn_802D3494(char*, float, float, float, float);
void fn_802CF0D8(char*, void (*)(void), char*);
void fn_802CEE34(char*, float, float, float, float);
void fn_802C8BDC(char*, float, float, float);
void fn_802C8A1C(char*, int, char*, int, int);
void fn_802C8A14(char*, int);
void fn_802C8E28(char*, int, float, float);
float GetScreenWidthF(void);                 // screen width
float GetScreenHeightF(void);                 // screen height
void fn_802D8ADC(char*, float);
}
#define MENU (o + 0x118b0)
#define BANNER (o + 0x1c3bc)
#define BAR (o + 0x1771c)
#define OPT (o + 0x1c558)
#define OBAR (o + 0x223c4)
struct Level { S32 x0; S32 id; unsigned Flags() { return gLevels.rows[id].flags; } };

// Build the pause menu (or end-of-level menu when +0x6cf1c is set): title panel, menu frame and
// items (Continue, Quit, Save Game unless disallowed, Control Information, Options, Juju Potions)
// with its Move/Select button bar, and the Options submenu frame with Move/Select/Back. The title
// sits lower during a boss fight. Widgets are members addressed from o (+0x118b0 menu, +0x1c3bc
// banner, +0x1771c button bar, +0x1c558 options, +0x223c4 options bar) (owns its literals).
extern "C" void fn_8005DB84(char* o)
{
    fn_802CEA2C(MENU);
    CMenuItem_AddChild(o, MENU);
    char* text;
    if (F(int, o, 0x6cf1c)) text = lbl_80350968;
    else text = lbl_80350978;
    float dy = 0.0f;
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_80350930)) dy = 91.0f;
    fn_802D24E4(MENU, F(int, o, 0x19c), 9, 0, 1, 1);
    fn_802D3024(MENU, 0.5f, 0.5f);
    fn_802D3130(MENU, 330.0f, dy + 260.0f);
    CMenuItem_SetColor(MENU, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802D31F4(MENU, 0x7000);
    CMenuItem_AddChild(o + 0x11a50, BANNER);
    if (F(int, o, 0x6cf1c)) {
        fn_802CDFF0(MENU, text);
        fn_802CE048(MENU, 75.0f, -4.0f, 0.5f);
        fn_802CE024(MENU, 0.82f, 0.48f, 0.14f, 1.0f);
        fn_802D24E4(BANNER, F(int, o, 0x19c), 0x12345678, 0, 1, 1);
        fn_802D3E30(BANNER);
    } else {
        fn_802D24E4(BANNER, F(int, o, 0x19c), 0x2a, 0, 1, 1);
        fn_802D30C8(BANNER, 0.8f, 0.8f);
        CMenuItem_SetPos(BANNER, fn_802D405C(BANNER) * 0.25f, 10.0f);
        fn_802CE048(MENU, 60.0f, -4.0f, 0.5f);
        CMenuItem_SetColor(BANNER, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D31F4(BANNER, 0x6000);
        fn_802CE024(MENU, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    CMenuItem_SetColor(o + 0x11a50, 0.7f, 1.0f, 0.7f, 1.0f);
    CMenuItem_SetColor(o + 0x147c0, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802CD864(MENU, 1);
    fn_802CED3C(MENU, 32.0f, -4.0f, 0.0f);
    fn_802CEC3C(MENU, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CEC54(MENU, 0.91f, 0.79f, 0.55f, 1.0f);
    if (F(int, F(char*, gWorld, 0x3a0), 4) <= 0x48) {
        fn_802D3130(MENU, F(float, o, 0x118dc), F(float, o, 0x118e0) + 32.0f);
        if (!F(int, o, 0x6cf1c)) BaseMenu_AddItem(MENU, lbl_8034D7D8, 0x100);
        BaseMenu_AddItem(MENU, lbl_80350980, 0x101);
        if (fn_800744A0(F(int, gGame, 0x54a4))) {
            Level* lv = F(Level*, gWorld, 0x3a0);
            if (!(lv->Flags() & 0x80) && lv->id != 0x17) BaseMenu_AddItem(MENU, lbl_8034DB04, 0x108);
        }
        BaseMenu_AddItem(MENU, lbl_8034DFB0, 0x116);
        BaseMenu_AddItem(MENU, lbl_8034C6CC, 0x10d);
        BaseMenu_AddItem(MENU, lbl_80350988, 0x169);
    }
    fn_802CF558(MENU, 1);
    fn_802CF6DC(MENU, 12.0f);
    fn_802D3494(MENU, 1.0f, 1.0f, 1.0f, 0.0f);
    fn_802CF0D8(MENU, fn_8005CBE4, o);
    fn_802CEE34(MENU, 8.0f, 8.0f, 0.0f, 48.0f);
    fn_802C8BDC(BAR, 32.0f, -4.0f, 0.5f);
    fn_802C8A1C(BAR, 0, lbl_8034CC14, F(int, o, 0x19c), 0x12);
    fn_802C8A1C(BAR, 1, lbl_8034CC1C, F(int, o, 0x19c), 0x17);
    fn_802D30C8(BAR, 1.0f, 1.1f);

    CMenuItem_AddChild(o, OPT);
    fn_802CD864(OPT, 1);
    fn_802D24E4(OPT, F(int, o, 0x19c), 9, 0, 1, 1);
    float x = GetScreenWidthF() * 0.7f;
    fn_802D3130(OPT, x, GetScreenHeightF() * 0.62f);
    fn_802D3024(OPT, 0.5f, 0.5f);
    CMenuItem_SetColor(OPT, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802D31F4(OPT, 0x7000);
    fn_802D8ADC(o + 0x1f26c, -4.0f);
    CMenuItem_SetColor(o + 0x1f26c, 0.82f, 0.48f, 0.14f, 1.0f);
    CMenuItem_SetColor(o + 0x1f468, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802CF558(OPT, 1);
    fn_802CED3C(OPT, 60.0f, -4.0f, 0.0f);
    fn_802CEC3C(OPT, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CEC54(OPT, 0.91f, 0.79f, 0.55f, 1.0f);
    fn_802CF0D8(OPT, fn_8005CBE4, o);
    fn_802D3494(OPT, 1.0f, 1.0f, 1.0f, 0.0f);
    fn_802CEE34(OPT, 8.0f, 8.0f, 0.0f, 48.0f);
    fn_802C8BDC(OBAR, 32.0f, -4.0f, 0.5f);
    fn_802C8A1C(OBAR, 0, lbl_8034CC14, F(int, o, 0x19c), 0x12);
    fn_802C8A1C(OBAR, 1, lbl_8034CC1C, F(int, o, 0x19c), 0x17);
    fn_802C8A1C(OBAR, 2, lbl_8034CFD4, F(int, o, 0x19c), 0x18);
    fn_802D30C8(OBAR, 1.0f, 1.1f);
    fn_802C8A14(OBAR, 1);
    fn_802C8E28(OBAR, 0, 35.0f, 3.0f);
    fn_802C8E28(OBAR, 1, 185.0f, 3.0f);
    fn_802C8E28(OBAR, 2, 325.0f, 3.0f);
    CMenuItem_AddChild(o, o + 0x31ca4);
    CMenuItem_AddChild(o, o + 0x4be8c);
}
