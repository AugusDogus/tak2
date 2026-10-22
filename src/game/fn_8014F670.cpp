// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_VZERO=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_VZERO=1 PPC_POKE=a1+0x560=1
// ppcdiff-run: --sane PPC_VZERO=1 PPC_POKE=a1+0x560=2,a1+0x5c4=0xffffffff
// ppcdiff-run: --sane PPC_VZERO=1 PPC_POKE=a1+0x560=3
// ppcdiff-run: --sane PPC_POKE=a1+0x560=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x560=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x560=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char* lbl_80405948;
float fn_802DD1A8(char*, int);
}
struct Probe { char pad[4]; VS1(a) virtual void Get(void* out); };
// Water tracking of the swim state (s; owner at +0, config at +8): the surface height +0x5ac comes from the
// owner's water probe (+0x3d0) when the in-water probe (+0x3cc) reports water, else it is the owner's height
// (+0x350) plus the larger of config +0x10 + 0.01 and +0x5f0. With depth = surface - height: state 1 turns into 3
// when deeper than config +0x10 or moving up (+0x68); +0x5b0 is set in state 2, or in state 3 with less than config
// +0xc of depth. The owner's position is kept in +0x5e4 (its y lowered to surface - +0x5f0 when shallower), the
// surface material comes from probe +0x3d4 (+0x5c4, with its value +0x5c8), and +0x5c0 is cleared.
extern "C" void fn_8014F670(char* s)
{
    PORT_TEMP0(S32, inWater);
    F(GP(Probe), F(GP(char), s, 0), 0x3cc)->Get(&inWater);
    if (inWater != 0) {
        F(GP(Probe), F(GP(char), s, 0), 0x3d0)->Get(s + 0x5ac);
    } else {
        float a = F(F32, F(GP(char), s, 8), 0x10) + 0.01f;
        float b = F(F32, s, 0x5f0);
        float base = F(F32, F(GP(char), s, 0), 0x350);
        float m = a;
        if (!OLe(b, a)) m = b;
        F(F32, s, 0x5ac) = base + m;
    }
    char* own = F(GP(char), s, 0);
    float depth = F(F32, s, 0x5ac) - F(F32, own, 0x350);
    if (F(S32, s, 0x560) == 1) {
        if (OGt(depth, F(F32, F(GP(char), s, 8), 0x10)) || !OLe(F(F32, own, 0x68), 0.0f)) F(S32, s, 0x560) = 3;
    }
    S32 st = F(S32, s, 0x560);
    S32 under = 0;
    if (st == 2) under = 1;
    else if (st == 3 && !OGe(depth, F(F32, F(GP(char), s, 8), 0xc))) under = 1;
    F(S32, s, 0x5b0) = under;
    F(Vec3f, s, 0x5e4) = F(Vec3f, F(GP(char), s, 0), 0x34c);
    if (!OGe(depth, F(F32, s, 0x5f0))) F(F32, s, 0x5e8) = F(F32, s, 0x5ac) - F(F32, s, 0x5f0);
    F(GP(Probe), F(GP(char), s, 0), 0x3d4)->Get(s + 0x5c4);
    if (F(S32, s, 0x5c4) != -1) F(F32, s, 0x5c8) = fn_802DD1A8(lbl_80405948, F(S32, s, 0x5c4));
    F(F32, s, 0x5c0) = 0.0f;
}
