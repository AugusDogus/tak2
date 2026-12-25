// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=5,0x803C5E60=0xffffffff
// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff,a1+0x64=0x40400000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0,0x803D5280=0x40800000
// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff,a1+0x64=0x42c80000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0,0x803D5280=0x40800000
// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff,a1+0x64=0x3f800000,a1+0x68=0,a1+0x6c=0
// ppcdiff-run: --sane PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff,a1+0x64=0x40400000,a1+0x68=0,a1+0x6c=0,a1+0x2b44=0x42c80000,0x803D5280=0x40800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a2+0=5,0x803C5E5C=7,0x803C5E60=0xffffffff
#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Timing { char pad[0x24]; F32 time; char p28[8]; F32 f30; float Time() const { return time; } };
struct Cata { char p0[0x34]; Vec3f pos; char p40[0x64 - 0x40]; Vec3f vel; char p70[0x2b44 - 0x70]; F32 bumpTime; };
struct Actor { U32 type; };
extern "C" {
extern TypeId lbl_803C5E5C[];
extern int lbl_80407084;
extern Timing lbl_803D525C;
int fn_801B10B8(Cata*, Actor*, void*, void*);
int fn_801C0C2C(const char*, Vec3f*, int, float, float);
}
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
extern "C" int fn_800E83B4(Cata* o, Actor* other, void* a, void* b)
{
    if ((other->type & lbl_803C5E5C[0].mask) == lbl_803C5E5C[0].value) return lbl_80407084;
    float sq = LenSq(o->vel);
    if (sq > 4.0f && lbl_803D525C.Time() > o->bumpTime + 2.0f) {
        fn_801C0C2C("cata_bump", &o->pos, 0, Clamp(sq * 0.01f, 0.0f, 1.0f), 0.0f);
    }
    o->bumpTime = lbl_803D525C.Time();
    return fn_801B10B8(o, other, a, b);
}
