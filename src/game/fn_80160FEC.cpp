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
extern const F32 lbl_80364D7C[];       // 0
extern GP(char) lbl_80404EDC;               // HUD
extern char lbl_80364784[];              // state name
extern char lbl_8035F6F4[], lbl_8035F700[];     // bone names
extern char lbl_80364770[], lbl_8036077C[];     // input names
U32 fn_80054618(char*, int, int);
void fn_8005559C(char*, int, int, float);       // HUD prompt
void fn_8010F194(void*, void*);
char* fn_8010F250(char* p);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
void fn_80155080(char*, const char*);
void fn_8023B958(void*, const char*, U8*);      // bone index by name
}
struct Meter { char pad[4]; VS1(a) virtual void Read(char* out); };
struct Probe { char pad[4]; virtual void Set(S32* v); };
// Entering another held-weapon state of a player component (sibling of fn_8015CE18; s, *s = player, handle +0xf0):
// the sub-state +0x110 is named, the hand bone indices saved and re-resolved, the handle's pair saved and replaced,
// the entry time kept (+0x1d8), two tables rebuilt, the meter +0x3f8 read into +0x1dc (copied to +0x1e0/+0x1e4)
// and the counters cleared. With the charge enabled +0x1fc is 1 and the prompt cleared; otherwise +0x1fc is 0 and
// +0x1f0 is 0 or the handle's +0x618 depending on fn_80054618. Then the component is hooked up, the input
// consumed, move 0x100 started, the player's +0x3e0 probe switched on and the HUD prompt cleared.
extern "C" void fn_80160FEC(char* s)
{
    fn_80155080(s + 0x110, lbl_80364784);
    char* p0 = F(GP(char), s, 0);
    F(U8, s, 0x209) = F(U8, p0, 0x6330);
    F(U8, s, 0x208) = F(U8, p0, 0x632f);
    fn_8023B958(p0, lbl_8035F6F4, (U8*)(p0 + 0x632f));
    fn_8023B958(F(GP(void), s, 0), lbl_8035F700, (U8*)(F(GP(char), s, 0) + 0x6330));
    char* hh = F(GP(char), s, 0xf0);
    char* pl = F(GP(char), s, 0);
    F(U8, s, 0x20a) = F(U8, hh, 0x28e0);
    F(U8, s, 0x20b) = F(U8, hh, 0x28e1);
    U8 b0 = F(U8, pl, 0x632f), b1 = F(U8, pl, 0x6330);
    F(U8, hh, 0x28e0) = b0;
    F(U8, hh, 0x28e1) = b1;
    F(F32, s, 0x1d8) = lbl_803D527C[0];
    F(S32, s, 0x1f8) = 0;
    char* h = F(GP(char), s, 0xf0);
    fn_80140B64(h + 0x128, h + 0x2e0);
    h = F(GP(char), s, 0xf0);
    fn_80140BC0(h + 0x128, h + 0x57c);
    F(GP(Meter), F(GP(char), s, 0), 0x3f8)->Read(s + 0x1dc);
    float v = F(F32, s, 0x1dc);
    F(F32, s, 0x1e0) = v;
    F(S32, s, 0x214) = 0;
    F(S32, s, 0x20c) = 0;
    F(F32, s, 0x1e4) = v;
    F(S32, s, 0x21c) = 0;
    if (F(S32, F(GP(char), s, 0xf0), 0x2824) != 0) {
        F(S32, s, 0x1fc) = 1;
        fn_801150F4(F(GP(char), s, 0), lbl_80364770, 0, 0);
        F(F32, s, 0x1f0) = lbl_80364D7C[0];
    } else {
        F(S32, s, 0x1fc) = 0;
        if (fn_80054618(fn_8010F250(F(GP(char), s, 0)), 0, 0) != 0) {
            F(F32, s, 0x1f0) = lbl_80364D7C[0];
            fn_801150F4(F(GP(char), s, 0), lbl_80364770, 1, 0);
        } else {
            F(F32, s, 0x1f0) = F(F32, F(GP(char), s, 0xf0), 0x618);
            fn_801150F4(F(GP(char), s, 0), lbl_80364770, 1, 0);
        }
    }
    fn_8010F194(F(GP(void), s, 0), s + 8);
    fn_801150F4(F(GP(char), s, 0), lbl_8036077C, 1, 0);
    fn_801187FC(F(GP(char), s, 0), 0x100, 1, 1, 0, 1);
    { Probe* pr = F(GP(Probe), F(GP(char), s, 0), 0x3e0); S32 on = 1; pr->Set(&on); }
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, lbl_80364D7C[0]);
}
