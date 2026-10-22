// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=1,a1+0x90=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=1,a1+0x90=3 PPC_VRET=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0 PPC_VRET=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0,a1+0x64=0x41200000,a1+0x2b44=0,0x803D5280=0x42c80000 PPC_VRET=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0,a1+0x64=0x41200000,a1+0x2b44=0x42c80000,0x803D5280=0x42c80000 PPC_VRET=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0,a1+0x64=0x40400000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0,0x803D5280=0x42c80000 PPC_VRET=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0,a1+0x64=0x3f800000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0,0x803D5280=0x42c80000 PPC_VRET=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D5280;                 // game time (unscaled)
extern char lbl_8035D9A8[];              // sound name
void fn_800E7C10(void* o);
void fn_800E7CA0(void* o);
void fn_801C0C2C(char*, Vec3f*, float, float, int);   // sound at a position with a volume
}
struct Hit {
    VS5(a)
    virtual S32 Ignored();               // 5
    VS5(b)
    virtual void Apply(void* a, void* b, S32 c);   // 11
};
// Impact of a thrown / rolling object (s) on `hit`: ignored once it is spent (+0x8c set with no hits left, +0x90).
// Refreshes two of its sub-states, lets the target take the hit (unless it reports "ignored") and, faster than 2
// (speed^2 over 4) and at least 2 s after the last impact (+0x2b44), plays the impact sound at its position with
// volume speed^2 * 0.01 clamped to 0..1. The impact time is then stored.
extern "C" void fn_800E6AF0(char* s, Hit* hit, void* a, void* b)
{
    float vx = F(F32, s, 0x64), vy = F(F32, s, 0x68), vz = F(F32, s, 0x6c);
    float v2 = vx * vx + vy * vy + vz * vz;
    if (F(S32, s, 0x8c) != 0 && F(S32, s, 0x90) <= 0) return;
    fn_800E7C10(s);
    fn_800E7CA0(s);
    if (hit->Ignored() != 0) return;
    hit->Apply(a, b, -1);
    if (!OLe(v2, 4.0f) && !OLe(lbl_803D5280, F(F32, s, 0x2b44) + 2.0f)) {
        float vol = v2 * 0.01f;
        float use = 0.0f;
        if (!OLt(vol, 0.0f)) {
            use = vol;
            if (!OLe(vol, 1.0f)) use = 1.0f;
        }
        fn_801C0C2C(lbl_8035D9A8, (Vec3f*)(s + 0x34), use, 0.0f, 0);
    }
    F(F32, s, 0x2b44) = lbl_803D5280;
}
