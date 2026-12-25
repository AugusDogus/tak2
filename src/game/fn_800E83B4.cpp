#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Timing { char pad[0x24]; F32 time; char p28[8]; F32 f30; float Time() const { return time; } };
struct Cata { char p0[0x34]; Vec3f pos; char p40[0x64 - 0x40]; Vec3f vel; char p70[0x2b44 - 0x70]; F32 bumpTime; };
struct Actor { U32 type; };
extern "C" {
extern TypeId kClass_Pickup[];
extern int lbl_80407084;
extern Timing gTime;
int fn_801B10B8(Cata*, Actor*, void*, void*);
int Sound__Play3DWithSourceAndVolumePitch(const char*, Vec3f*, float, float, int);
}
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
extern "C" int fn_800E83B4(Cata* o, Actor* other, void* a, void* b)
{
    if ((other->type & kClass_Pickup[0].mask) == kClass_Pickup[0].value) return lbl_80407084;
    float sq = LenSq(o->vel);
    if (sq > 4.0f && gTime.Time() > o->bumpTime + 2.0f) {
        Sound__Play3DWithSourceAndVolumePitch("cata_bump", &o->pos, Clamp(sq * 0.01f, 0.0f, 1.0f), 0.0f, 0);
    }
    o->bumpTime = gTime.Time();
    return fn_801B10B8(o, other, a, b);
}
