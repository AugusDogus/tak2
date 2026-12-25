// ppcdiff: vfill=1 vstk=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_80054618=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_80054618=0
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern char lbl_8035F6F4[], lbl_8035F700[];     // bone names
extern char lbl_8036077C[];     // input name
U32 fn_80054618(char*, int, int);
void fn_8010F194(void*, void*);
char* fn_8010F250(char* p);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
int fn_8023B958(void*, const char*, U8*);      // bone index by name
}
struct Meter { char pad[4]; VS1(a) virtual void Read(char* out); };
struct Probe { char pad[4]; virtual void Set(S32* v); };
// Entering a held-weapon state of a player component (s; *s = player, handle s+0xf0): the player's two hand bone
// indices are saved and re-resolved, the handle's own pair saved and replaced, flags 0x88000000 of +0x1c4 cleared
// and the entry time kept (+0x198), two tables of the handle rebuilt, the meter +0x3fc read into +0x1a8 (copied to
// +0x1ac/+0x1b0). With the charge enabled (+0x2824) flag 0x20000000 is set, the state object is s+0x150 and the
// prompt cleared; otherwise the flag is cleared, the state object is s+0x130 and +0x1bc is 0 or the handle's
// +0x618 depending on fn_80054618. Then the component is hooked up, the input consumed, move 0x100 started and the
// player's +0x3e0 probe switched on.
extern "C" void fn_8015CE18(char* s)
{
    char* pl = F(GP(char), s, 0);
    F(U8, s, 0x1d1) = F(U8, pl, 0x6330);
    F(U8, s, 0x1d0) = F(U8, pl, 0x632f);
    fn_8023B958(pl, lbl_8035F6F4, (U8*)(pl + 0x632f));
    fn_8023B958(F(GP(void), s, 0), lbl_8035F700, (U8*)(F(GP(char), s, 0) + 0x6330));
    char* h = F(GP(char), s, 0xf0);
    char* own = F(GP(char), s, 0);
    F(U8, s, 0x1d2) = F(U8, h, 0x28e0);
    F(U8, s, 0x1d3) = F(U8, h, 0x28e1);
    U8 left = F(U8, own, 0x632f), right = F(U8, own, 0x6330);
    F(U8, h, 0x28e0) = left;
    F(U8, h, 0x28e1) = right;
    F(F32, s, 0x198) = lbl_803D527C[0];
    F(U32, s, 0x1c4) &= ~0x08000000;
    F(U32, s, 0x1c4) &= ~0x80000000;
    fn_80140B64(F(GP(char), s, 0xf0) + 0x128, F(GP(char), s, 0xf0) + 0x490);
    fn_80140BC0(F(GP(char), s, 0xf0) + 0x128, F(GP(char), s, 0xf0) + 0x590);
    F(GP(Meter), F(GP(char), s, 0), 0x3fc)->Read(s + 0x1a8);
    F(F32, s, 0x1b0) = F(F32, s, 0x1ac) = F(F32, s, 0x1a8);
    F(U32, s, 0x1c4) &= ~0x10000000;
    if (F(S32, F(GP(char), s, 0xf0), 0x2824) != 0) {
        F(U32, s, 0x1c4) |= 0x20000000;
        char* path = s + 8;
        F(GP(char), path, 0x30) = s + 0x150;
        fn_801150F4(F(GP(char), s, 0), "chickenFlap", 0, 0);
        F(F32, s, 0x1bc) = 0.0f;
    } else {
        F(U32, s, 0x1c4) &= ~0x20000000;
        char* path = s + 8;
        F(GP(char), path, 0x30) = s + 0x130;
        if (fn_80054618(fn_8010F250(F(GP(char), s, 0)), 0, 0) != 0) {
            F(F32, s, 0x1bc) = 0.0f;
            fn_801150F4(F(GP(char), s, 0), "chickenFlap", 1, 0);
        } else {
            F(F32, s, 0x1bc) = F(F32, F(GP(char), s, 0xf0), 0x618);
            fn_801150F4(F(GP(char), s, 0), "chickenFlap", 1, 0);
        }
    }
    F(F32, s, 0x1c0) = 0.0f;
    fn_8010F194(F(GP(void), s, 0), s + 8);
    fn_801150F4(F(GP(char), s, 0), lbl_8036077C, 1, 0);
    fn_801187FC(F(GP(char), s, 0), 0x100, 1, 1, 0, 1);
    Probe* pr = F(GP(Probe), F(GP(char), s, 0), 0x3e0);
    PORT_TEMP0(S32, on);
    on = 1;
    pr->Set(&on);
}
