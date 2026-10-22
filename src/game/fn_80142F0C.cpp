// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1b PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c,a1+0x94=0x41200000,a1+0x98=0x3f800000,a1+0x9c=0x3f800000 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c,a1+0x94=0xc1200000,a1+0x98=0x3f800000,a1+0x9c=0xbf800000 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c,a1+0x94=0x459c4000,a1+0x98=0x3f800000,a1+0x9c=0 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c,a1+0x94=0xc59c4000,a1+0x98=0x3f800000,a1+0x9c=0 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_ARGS=a1=0x92200000,f1=0.5 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3,0x92200000=0x92300000,0x92300370=0x41200000,0x92200098=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92200000,f1=0.5 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3,0x92200000=0x92300000,0x92300370=0xc1200000,0x92200098=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92200000,f1=0.5 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3,0x92200000=0x92300000,0x92300370=0x459c4000,0x92200098=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92200000,f1=0.5 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3,0x92200000=0x92300000,0x92300370=0xc59c4000,0x92200098=0x3f800000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char* lbl_80404F64;
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
void fn_80143278(char* s, float t);      // step back along the path
void fn_8014344C(char* s, float t);      // step forward along the path
void fn_80144698(char*);
}
// An angle limited to +-1000 (else 0) and wrapped into -pi..pi.
static inline float Wrap(float a)
{
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f)) a = 0.0f;
    float pi = lbl_80406F68;
    if (!OGe(a, -pi)) {
        do a += lbl_80406F6C; while (OLt(a, -pi));
    }
    if (!OLe(a, pi)) {
        do a -= lbl_80406F6C; while (OGt(a, pi));
    }
    return a;
}
// Step of the path follower (s; owner at +0) over dt: the owner's heading +0x36c turns at the rate +0x98 (from
// the follower's own heading +0x94 in level 0x1c, else from the owner's +0x370), wrapped; +0xa8 is cleared, the
// follower advances or backs up along its path by the sign of its speed +0x9c, and fn_80144698 applies the result.
extern "C" void fn_80142F0C(char* s, float dt)
{
    char* own = F(GP(char), s, 0);
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x1c) F(F32, own, 0x36c) = Wrap(F(F32, s, 0x98) * dt + F(F32, s, 0x94));
    else F(F32, own, 0x36c) = Wrap(F(F32, s, 0x98) * dt + F(F32, own, 0x370));
    float v = F(F32, s, 0x9c);
    F(S32, s, 0xa8) = 0;
    if (!OLe(v, 0.0f)) fn_8014344C(s, dt);
    else if (!OGe(v, 0.0f)) fn_80143278(s, dt);
    fn_80144698(s);
}
