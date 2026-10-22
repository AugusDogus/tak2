#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92100000,0x92105bc4=0x92200000,0x92200084=1
// ppcdiff-run: PPC_RET=fn_80214620=1 PPC_POKE=a1+0=0x92100000,0x92105bc4=0x92200000,0x92200084=0
// ppcdiff-run: PPC_RET=fn_80214620=0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff: vfill=1 vstk=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80404EDC;               // HUD
extern char lbl_8035F6F4[], lbl_8035F700[];     // bone names
extern char lbl_8036077C[];              // input name
void fn_8005559C(char*, int, int, float);       // HUD prompt
void fn_801001B0(char* p, Vec3f* off);   // in a2=3
void fn_8010F194(void*, void*);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera of a mode
void fn_8023B958(void*, const char*, U8*);      // bone index by name
}
struct Probe { char pad[4]; virtual void Set(S32* v); };
struct Cam { char pad[0xc]; VS4(a) virtual int Mode(); };
// Entering a ride state of a player component (s; *s = player, ride handle s+0xf0): the player's two hand bone
// indices are saved and re-resolved, the handle's own pair saved and replaced by the player's, two tables of the
// handle rebuilt, the component hooked up (fn_8010F194), the input consumed and move 0x100 started; the player's
// +0x3e0 probe is switched on, the camera goes to mode 5 (old mode kept in s+0x184, view saved for blending) with the
// offset (0, 3.5, -4), the HUD prompt is cleared, the player's +0x6374 saved (s+0x170) and set to -1, and the
// state's counters zeroed.
extern "C" void fn_8017C7B4(char* s)
{
    char* pl = F(GP(char), s, 0);
    F(U8, s, 0x159) = F(U8, pl, 0x6330);
    F(U8, s, 0x158) = F(U8, pl, 0x632f);
    fn_8023B958(pl, lbl_8035F6F4, (U8*)(pl + 0x632f));
    fn_8023B958(F(GP(void), s, 0), lbl_8035F700, (U8*)(F(GP(char), s, 0) + 0x6330));
    char* h = F(GP(char), s, 0xf0);
    pl = F(GP(char), s, 0);
    F(U8, s, 0x15a) = F(U8, h, 0x28e0);
    F(U8, s, 0x15b) = F(U8, h, 0x28e1);
    U8 b1 = F(U8, pl, 0x6330), b0 = F(U8, pl, 0x632f);
    F(U8, h, 0x28e1) = b1;
    F(U8, h, 0x28e0) = b0;
    h = F(GP(char), s, 0xf0);
    fn_80140B64(h + 0x128, h + 0x4fc);
    h = F(GP(char), s, 0xf0);
    fn_80140BC0(h + 0x128, h + 0x568);
    fn_8010F194(F(GP(void), s, 0), s + 8);
    fn_801150F4(F(GP(char), s, 0), lbl_8036077C, 1, 0);
    fn_801187FC(F(GP(char), s, 0), 0x100, 1, 1, 0, 1);
    PORT_TEMP0(S32, on);
    on = 1;
    F(GP(Probe), F(GP(char), s, 0), 0x3e0)->Set(&on);
    char* cm = F(GP(char), F(GP(char), s, 0), 0x5bc4);
    F(S32, s, 0x184) = F(GP(Cam), cm + 0x70, 0x10)->Mode();
    if (fn_80214620(cm + 0x70, 5) != 0) {
        F(F32, cm, 0x8c) = 0.0f;
        if (F(S32, cm, 0x84) != 0) {
            F(F32, cm, 0x8c) = F(F32, cm, 0x88);
            U32 wx = F(U32, cm, 0x40), wz = F(U32, cm, 0x48), wy = F(U32, cm, 0x44);
            F(U32, cm, 0x94) = wx;
            F(U32, cm, 0x9c) = wz;
            F(U32, cm, 0x98) = wy;
            for (int i = 0; i < 9; i++)
                F(F32, cm, 0xa0 + i * 4) = F(F32, cm, 0x4c + i * 4);
        }
    }
    char* c = fn_8021467C(cm + 0x70, 5);
    PORT_TEMP(Vec3f, off)(0.0f, 3.5f, -4.0f);
    fn_801001B0(c, &off);
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
    pl = F(GP(char), s, 0);
    F(U32, s, 0x170) = F(U32, pl, 0x6374);
    F(S32, pl, 0x6374) = -1;
    F(S32, s, 0x198) = 0;
    F(S32, s, 0x15c) = 0;
    F(S32, s, 0x160) = 0;
    F(S32, s, 0x164) = 0;
    F(S32, s, 0x16c) = 0;
    F(S32, s, 0x190) = 0;
    F(S32, s, 0x174) = 0;
    F(S32, s, 0x19c) = 0;
}
