// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct M33 {
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Actor {
    char pad[0x30];
    VS8(a) VS2(b) virtual Vec3f* Pos();   // vptr at +0x30
};
struct Target : Actor {
    char pad34[0x40 - 0x34];
    M33 rot;
};
struct Cam {
    char pad[0x10];
    GP(Target) target;
    char pad14[0x2c - 0x14];
    Vec3f eye;                        // 0x2c
    char pad38[0x50 - 0x38];
    Vec3f look;                       // 0x50
};
struct Tuning { char pad[0x1c]; F32 rate; };
extern "C" {
extern float lbl_80405720;            // distance in front of the target
extern float lbl_80405724;            // height above it
extern float lbl_80405728;            // follow speed
extern Tuning lbl_803D525C;
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Next look-at point: the target's position plus some distance ahead of it, approached from the current one.
extern "C" Vec3f fn_80211FB8(Cam* o, Vec3f* shake)
{
    Vec3f pos = *o->target->Pos();
    Vec3f ahead;
    ahead = o->target->rot.Fwd();
    ahead *= lbl_80405720;
    Vec3f goal = pos + ahead;
    float dot = 1.0f;
    if (lbl_80405720 != 0.0f) {
        Vec3f a;
        a = pos - o->eye;
        SetY(a, 0.0f);
        NormFast(a);
        Vec3f b;
        b = goal - pos;
        SetY(b, 0.0f);
        b.Normalize();
        dot = Dot(a, b);
    }
    goal.y += lbl_80405724 * dot;
    Vec3f d = goal - o->look;
    float len = d.Length();
    float step = lbl_80405728 * len * lbl_803D525C.rate;
    float y = goal.y;
    if (len > 0.0f) {
        NormFast(d);
        d *= step;
    }
    goal = o->look + d + *shake;
    goal.y = Y(o->look);
    goal.y += (y - Y(o->look)) * lbl_803D525C.rate * 3.0f;
    return goal;
}
