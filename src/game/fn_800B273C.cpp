#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x904=1,0x80404F64=0x92100000,0x921003e4=1,0x921003dc=0x92200000
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x904=1,0x80404F64=0x92100000,0x921003e4=1,0x921003dc=0x92200000,0x9220653c=0x41200000 PPC_RET=fn_8023B9F8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x904=0,a1+0xa7c=0,a1+0x820=0,a1+0x8dc=0,a1+0x8e0=0,a1+0x7c8=0,a1+0x990=0,a1+0x994=0,a1+0xacc=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=5,a1+0x904=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x904=1,0x80404F64=0x92100000,0x921003e4=1,0x921003dc=0x92200000 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_80368888[], lbl_80368868[], lbl_80368798[], lbl_80368930[];   // vtables of this class
extern char lbl_8034B96C[];              // node name
void fn_80092C0C(char*, int);            // base destructor
void fn_800B64D0(char*);
void fn_800D2E30(char*, float);
void fn_801BB9E0(void*);                 // delete
void fn_801C0E70(char*);
char* fn_8023B9F8(void*, const char*);   // find node
void fn_80287308(void* p);
void fn_80291AE4(void*, int);
void fn_80294BF0(void*);
void fn_802AD470(void*, float);
}
struct Globals {
    char pad[0x3dc]; GP(char) players[2]; U32 count;
    char* Get(U32 i) { return i < count ? (char*)players[i] : 0; }
};
// Destructor of a creature (s): vtables set, fn_800D2E30(0), its five attached effects (+0x990) and two emitters
// (+0xacc) released; kind 6 with +0x904 set also resets player 0's screen-pulse spring (+0x6534 position, +0x6538
// rest, +0x653c speed: both set to 1, one spring step run, restarted at 0.1 once it reaches 8) and applies it to
// the named node; then the group slot, sounds, effects and the buffer +0x7c8 are released and the base destructor
// runs.
extern "C" void fn_800B273C(char* s, int flags)
{
    F(GP(char), s, 0x190) = lbl_80368888;
    F(GP(char), s, 0x1ac) = lbl_80368868;
    F(GP(char), s, 0x4ac) = lbl_80368798;
    F(GP(char), s, 0x30) = lbl_80368930;
    fn_800D2E30(s, 0.0f);
    for (int i = 0; i < 5; i++)
        if (F(GP(void), s, 0x990 + i * 4) != 0) fn_80287308(F(GP(void), s, 0x990 + i * 4));
    for (int j = 0; j < 2; j++)
        if (F(GP(void), s, 0xacc + j * 4) != 0) fn_80291AE4(F(GP(void), s, 0xacc + j * 4), 0);
    if (F(S32, s, 0x824) == 6 && F(S32, s, 0x904) != 0) {
        Globals* g = (Globals*)lbl_80404F64;
        F(F32, g->Get(0), 0x6534) = 1.0f;
        F(F32, g->Get(0), 0x6538) = 1.0f;
        char* p = g->Get(0);
        float x = F(F32, p, 0x6534), v = F(F32, p, 0x653c);
        v = v + ((x - F(F32, p, 0x6538)) * -0.2f + v * -0.1f);
        x = x + v;
        F(F32, p, 0x653c) = v;
        F(F32, p, 0x6534) = x;
        if (!OLt(x, 8.0f)) {
            F(F32, p, 0x6534) = 0.1f;
            F(F32, p, 0x6538) = 0.1f;
            F(F32, p, 0x653c) = 0.0f;
        }
        char* node = fn_8023B9F8(p, lbl_8034B96C);
        if (node != 0) fn_802AD470(node, F(F32, p, 0x6534));
    }
    if (F(S32, s, 0xa7c) != 0) fn_800B64D0(s);
    if (F(S32, s, 0x820) != 0) F(S32, s, 0x820) = 0;
    fn_801C0E70(s + 0x8e8);
    fn_801C0E70(s + 0x8ec);
    if (F(GP(void), s, 0x8dc) != 0) fn_80294BF0(F(GP(void), s, 0x8dc));
    if (F(GP(void), s, 0x8e0) != 0) fn_80294BF0(F(GP(void), s, 0x8e0));
    if (F(GP(void), s, 0x7c8) != 0) fn_801BB9E0(F(GP(void), s, 0x7c8));
    fn_80092C0C(s, flags);
}
