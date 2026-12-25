// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=1,a1+0x90=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=1,a1+0x90=3 PPC_VRET=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0 PPC_VRET=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0,a1+0x64=0x41200000,a1+0x2b44=0,0x803D5280=0x42c80000 PPC_VRET=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0,a1+0x64=0x41200000,a1+0x2b44=0x42c80000,0x803D5280=0x42c80000 PPC_VRET=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0,a1+0x64=0x40400000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0,0x803D5280=0x42c80000 PPC_VRET=0
// ppcdiff-run: --sane PPC_POKE=a1+0x8c=0,a1+0x64=0x3f800000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0,0x803D5280=0x42c80000 PPC_VRET=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Timing { char pad[0x24]; F32 time; char p28[8]; F32 f30; float Time() const { return time; } };
struct Cata { char p0[0x34]; Vec3f pos; char p40[0x64 - 0x40]; Vec3f vel; char p70[0x8c - 0x70]; S32 spent; S32 hits; char p94[0x2b44 - 0x94]; F32 bumpTime;
    int Dead() const { int r = 0; if (spent && hits <= 0) r = 1; return r; } };
struct Hit {
    VS5(a)
    virtual S32 Ignored();               // 5
    VS5(b)
    virtual int Apply(void* a, void* b, S32 c);   // 11
};
extern "C" {
extern Timing lbl_803D525C;
void fn_800E7C10(Cata* o);
void fn_800E7CA0(Cata* o);
int fn_801C0C2C(const char*, Vec3f*, float, float, int);   // sound at a position with a volume
}
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Impact of a thrown / rolling object (s) on `hit`: ignored once it is spent (+0x8c set with no hits left, +0x90).
// Refreshes two of its sub-states, lets the target take the hit (unless it reports "ignored") and, faster than 2
// (speed^2 over 4) and at least 2 s after the last impact (+0x2b44), plays the impact sound at its position with
// volume speed^2 * 0.01 clamped to 0..1. The impact time is then stored.
extern "C" void fn_800E6AF0(Cata* s, Hit* hit, void* a, void* b)
{
    float sq = LenSq(s->vel);
    float speedSq = LenSq(s->vel);
    if (s->Dead()) return;
    fn_800E7C10(s);
    fn_800E7CA0(s);
    if (hit->Ignored()) return;
    hit->Apply(a, b, -1);
    if (sq > 4.0f && lbl_803D525C.Time() > s->bumpTime + 2.0f) {
        fn_801C0C2C("cata_bump", &s->pos, Clamp(sq * 0.01f, 0.0f, 1.0f), 0.0f, 0);
    }
    s->bumpTime = lbl_803D525C.Time();
}
