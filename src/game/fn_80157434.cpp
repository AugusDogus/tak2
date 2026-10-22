// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_POKE=0x80406F70=0xbf800000
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x28
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x27
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char* lbl_80404F64;
extern F32 lbl_80406F70;                 // pi / 2
extern char lbl_80364784[];              // effect / sound set name
extern char lbl_8036077C[], lbl_8035BB80[], lbl_80364770[];   // prompt / animation names
void fn_8010F194(void*, void*);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);
void fn_80155080(char*, const char*);
}
struct Probe { char pad[4]; virtual void Set(void* v); };
// Start of a slide-like player state (s; owner at +0, state block at +0xf0): loads its set (+0xf4), links the
// state data, sets the prompts, starts moves 0x1d00 and 0x5400, enables the owner's probe +0x3e0, resets the
// block's turn (+0x6b8 = 1, +0x6bc = 0 clamped to +-lbl_80406F70, +0x6c0 = 0) and its push (+0x6e0, +0x6e4). In
// level 0x28 the tuning is overridden: +0x134 = 40, +0x154 = 0.22, +0x160 = 0.12, +0x180 = 0.
extern "C" void fn_80157434(char* s)
{
    fn_80155080(s + 0xf4, lbl_80364784);
    fn_8010F194(F(GP(char), s, 0), s + 8);
    fn_801150F4(F(GP(char), s, 0), lbl_8036077C, 1, 0);
    fn_801187FC(F(GP(char), s, 0), 0x1d00, 1, 1, 0, 1);
    {
        Probe* pr = F(GP(Probe), F(GP(char), s, 0), 0x3e0);
        S32 on = 1;
        pr->Set(&on);
    }
    fn_801150F4(F(GP(char), s, 0), lbl_8035BB80, 0, 0);
    fn_801150F4(F(GP(char), s, 0), lbl_80364770, 1, 0);
    fn_801187FC(F(GP(char), s, 0), 0x5400, 0, 0, 0, 1);
    float lim = lbl_80406F70;
    char* b = F(GP(char), s, 0xf0);
    F(S32, b, 0x6b8) = 1;
    float x = 0.0f;
    if (!OGe(x, -lim)) F(F32, b, 0x6bc) = -lim;
    else if (!OLe(x, lim)) F(F32, b, 0x6bc) = lim;
    else F(F32, b, 0x6bc) = x;
    F(F32, b, 0x6c0) = 0.0f;
    b = F(GP(char), s, 0xf0);
    F(S32, b, 0x6e0) = 0;
    F(F32, b, 0x6e4) = 0.0f;
    F(F32, b, 0x6ec) = 0.0f;
    F(F32, b, 0x6e8) = 0.0f;
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x28) {
        F(F32, s, 0x134) = 40.0f;
        F(F32, s, 0x154) = 0.22f;
        F(F32, s, 0x180) = 0.0f;
        F(F32, s, 0x160) = 0.12f;
    }
}
