#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LevelInfo { char pad[0x20]; S32 flags; char pad2[0x10]; };
struct Level { S32 f0; S32 id; };
struct Globals {
    char p0[0x3a0]; GP(Level) level; char p3a4[0x38];
    GP(char) players[2]; U32 count;
    char* Player0() { char* p = 0; if (count) p = players[0]; return p; }
};
extern "C" {
extern GP(Globals) gWorld;
extern LevelInfo gLevels[];           // level table
float fn_802D403C(char*);
int fn_8013D230(char*);
void fn_802D2690(char*);
void fn_802D24E4(char*, int, int, int, int, int);
void CMenuItem_SetPos(char*, float, float);   // set position
float fn_802D405C(char*);                // width
float GetScreenWidthF(void);                 // screen width
float GetScreenHeightF(void);                 // screen height
void fn_802D31F4(char*, int);
void CMenuItem_SetColor(char*, float, float, float, float);
void fn_802D3198(char*, float);
void Sphere__EnsureAnimSet(char*, int);
void fn_802D4BDC(char*, float, float, float, float);
void fn_802D1F1C(char*);
void fn_802C71CC(char*, int);
void fn_802C6DA8(char*, float, float);   // add key (time, value)
void UiAnimator__Restart(char*, int);
}
// Fade a widget in from alpha v, hold it, and fade it out again.
#define PULSE(w, v) \
    if (F(GP(char), s, (w) + 0x164) && !hide) { \
        fn_802D1F1C(F(GP(char), s, (w) + 0x164)); \
        fn_802C71CC(F(GP(char), s, (w) + 0x164) + 0x304, 1); \
        fn_802C6DA8(F(GP(char), s, (w) + 0x164) + 0x304, 0.0f, v); \
        fn_802C6DA8(F(GP(char), s, (w) + 0x164) + 0x304, 1.0f, 1.0f); \
        fn_802C6DA8(F(GP(char), s, (w) + 0x164) + 0x304, 4.0f, 1.0f); \
        fn_802C6DA8(F(GP(char), s, (w) + 0x164) + 0x304, 5.0f, 0.0f); \
        UiAnimator__Restart(F(GP(char), s, (w) + 0x164) + 0x304, 0); \
    }

// Player health HUD (frame +0x27068, fill +0x27204, icon +0x273a0): on first show or when forced,
// lay the widgets out (top left, or next to the frame in the special vehicle state), set the
// fill to the health fraction (+0x21c / +0x220) and start the fade-in pulses; otherwise just update
// the fill and pulse from the widgets' current alpha (+0x60). Hidden while riding (state 0xb with
// mode 0xf).
extern "C" void fn_8005A4CC(char* s, int force)
{
    char* p = gWorld->Player0();
    int hide = 0;
    float a = fn_802D403C(s + 0x27068);
    if (F(S32, p, 0x32c) == 0xb) hide = fn_8013D230(F(GP(char), p, 0x438)) == 0xf;
    if (F(GP(char), s, 0x271cc)) a *= F(F32, s, 0x270c8);
    if (force) a = 0.0f;
    if (a == 0.0f) {
        fn_802D2690(s + 0x27068);
        fn_802D2690(s + 0x27204);
        fn_802D2690(s + 0x273a0);
        if (gLevels[gWorld->level->id].flags & 0x200) {
            if (gWorld->level->id == 2 || gWorld->level->id == 0x26) fn_802D24E4(s + 0x273a0, F(S32, s, 0x1a8), 0x10, 0, 1, 1);
            else fn_802D24E4(s + 0x273a0, F(S32, s, 0x1a8), 0x11, 0, 1, 1);
        } else {
            fn_802D24E4(s + 0x273a0, F(S32, s, 0x1a8), 0xd, 0, 1, 1);
        }
        fn_802D24E4(s + 0x27068, F(S32, s, 0x1a8), 0xf, 0, 1, 1);
        fn_802D24E4(s + 0x27204, F(S32, s, 0x1a8), 0xe, 0, 1, 1);
        if (hide) {
            CMenuItem_SetPos(s + 0x27068, 40.0f, 30.0f);
            CMenuItem_SetPos(s + 0x27204, 40.0f, 30.0f);
            CMenuItem_SetPos(s + 0x273a0, fn_802D405C(s + 0x27068) + 40.0f + 15.0f, 30.0f);
        } else {
            float x = GetScreenWidthF() * 0.5f - fn_802D405C(s + 0x27068) * 0.5f;
            CMenuItem_SetPos(s + 0x27068, x, GetScreenHeightF() * 0.05f);
            x = GetScreenWidthF() * 0.5f - fn_802D405C(s + 0x27068) * 0.5f;
            CMenuItem_SetPos(s + 0x27204, x, GetScreenHeightF() * 0.05f);
            x = GetScreenWidthF() * 0.5f + fn_802D405C(s + 0x27068) * 0.5f + 15.0f;
            CMenuItem_SetPos(s + 0x273a0, x, GetScreenHeightF() * 0.05f);
        }
        fn_802D31F4(s + 0x27068, 200);
        CMenuItem_SetColor(s + 0x27068, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_802D3198(s + 0x27068, fn_802D405C(s + 0x27068) * 1.4f);
        Sphere__EnsureAnimSet(s + 0x27068, 0);
        fn_802D3198(s + 0x27204, fn_802D405C(s + 0x27204) * 1.4f);
        fn_802D4BDC(s + 0x27204, 0.0f, 0.0f, F(F32, p, 0x21c) / F(F32, p, 0x220) * 0.71428573f, 1.0f);
        fn_802D31F4(s + 0x27204, 100);
        if (F(F32, p, 0x21c) / F(F32, p, 0x220) == 0.0f) CMenuItem_SetColor(s + 0x27204, 1.0f, 1.0f, 1.0f, 0.0f);
        else CMenuItem_SetColor(s + 0x27204, 1.0f, 1.0f, 1.0f, 1.0f);
        Sphere__EnsureAnimSet(s + 0x27204, 0);
        fn_802D31F4(s + 0x273a0, 300);
        CMenuItem_SetColor(s + 0x273a0, 1.0f, 1.0f, 1.0f, 1.0f);
        Sphere__EnsureAnimSet(s + 0x273a0, 0);
        PULSE(0x27068, 0.1f)
        PULSE(0x27204, 0.1f)
        PULSE(0x273a0, 0.1f)
    } else {
        fn_802D4BDC(s + 0x27204, 0.0f, 0.0f, F(F32, p, 0x21c) / F(F32, p, 0x220) * 0.71428573f, 1.0f);
        PULSE(0x27068, F(F32, s, 0x270c8))
        PULSE(0x27204, F(F32, s, 0x27264))
        PULSE(0x273a0, F(F32, s, 0x27400))
    }
}
