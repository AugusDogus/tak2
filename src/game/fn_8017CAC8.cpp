#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=1,a1+0x190=1,a1+0x164=0 PPC_RET=fn_802ABEEC=0x6a01
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=1,a1+0x190=1,a1+0x164=0 PPC_RET=fn_802ABEEC=0x6a00
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=1,a1+0x190=0,a1+0x164=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0x3f800000 PPC_ARGS=f1=0.016
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0x3c000000 PPC_ARGS=f1=0.016
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0xbf800000 PPC_ARGS=f1=0.016
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0xbc000000 PPC_ARGS=f1=0.016
// ppcdiff-run: --sane PPC_POKE=a1+0x16c=0,a1+0x164=1,a1+0x168=0 PPC_ARGS=f1=0.016
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
void fn_800862D4(char*, int);
void* fn_80086358(void*, int);
void fn_8011E288(void*, int);
void fn_8011E528(char*);
void fn_8017C720(char*);
void fn_8017CD7C(char*);
int fn_802ABEEC(char*, int);             // current animation id
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Per-frame update of the ride-weapon state (s; owner at +0) over dt: when armed (+0x16c, +0x190) and the owner
// plays animation 0x6a01, the launcher (owner +0x5bfc) is loaded with item +0x18c and count +0x194, gets range 5
// and the owner's forward axis as its direction, is reset and fired, and fn_8017CD7C runs. The cooldown +0x168
// (while +0x164 is set) moves towards 0 by dt and fn_8017C720 runs once it is there.
extern "C" void fn_8017CAC8(char* s, float dt)
{
    if (F(S32, s, 0x16c) != 0 && F(S32, s, 0x190) != 0 &&
        (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0) == 0x6a01) {
        fn_800862D4(F(GP(char), s, 0) + 0x5c4c, F(S32, s, 0x18c));
        char* own = F(GP(char), s, 0);
        S32 count = F(S32, s, 0x194);
        fn_80086358(own + 0x5c4c, F(S32, s, 0x18c));
        F(S32, own, 0x5fa0) = count;
        F(F32, F(GP(char), s, 0), 0x5fb0) = 5.0f;
        own = F(GP(char), s, 0);
        float fx = F(F32, own, 0x58), fy = F(F32, own, 0x5c), fz = F(F32, own, 0x60);
        F(F32, own, 0x5fa4) = fx;
        F(F32, own, 0x5fac) = fz;
        F(F32, own, 0x5fa8) = fy;
        F(S32, F(GP(char), s, 0), 0x5fc0) = 0;
        fn_8011E288(F(GP(char), s, 0) + 0x5bfc, 0);
        fn_8011E528(F(GP(char), s, 0) + 0x5bfc);
        fn_8017CD7C(s);
    }
    if (F(S32, s, 0x164) != 0) {
        float t = F(F32, s, 0x168);
        if (!OLe(t, 0.0f)) {
            t -= dt;
            F(F32, s, 0x168) = t;
            if (!OGe(t, 0.0f)) F(F32, s, 0x168) = 0.0f;
        } else if (!OGe(t, 0.0f)) {
            t += dt;
            F(F32, s, 0x168) = t;
            if (!OLe(t, 0.0f)) F(F32, s, 0x168) = 0.0f;
        }
        if (!OGe(Fabs(F(F32, s, 0x168)), 1e-7f)) fn_8017C720(s);
    }
}
