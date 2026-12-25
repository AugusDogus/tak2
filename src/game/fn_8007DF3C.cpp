#include "port/types.h"
#include "math/vec.h"
// Column form: M * v.
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; NormFast(Self(r)); return r; }
struct Missile {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char pad70[0x1f8 - 0x70];
    Mtx33 inv; char pad21c[0x30c - 0x21c]; Vec3f force; char pad318[0x3dc - 0x318]; GP(Missile) target;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void AddForce(const Vec3f& f) { force += MulCol(inv, f); }
};
extern "C" int fn_8007F7A8(Missile*);
// Homing: drop a lost target; otherwise push toward the target (flat direction x10) and brake the
// flat velocity direction (x -5), both through the orientation (+0x40) and body (+0x1f8) matrices
// into the force accumulator (+0x30c).
extern "C" void fn_8007DF3C(Missile* o)
{
    if (!o->target) return;
    if (!fn_8007F7A8(o)) {
        o->target = 0;
        return;
    }
    Vec3f d = o->target->Pos() - o->Pos();
    SetY(d, 0.0f);
    d.Normalize();
    Vec3f a = d * 10.0f;
    a = MulCol(o->Rot(), a);
    o->AddForce(a);
    Vec3f v = o->vel;
    Vec3f e = Unit(v) * -5.0f;
    SetY(e, 0.0f);
    e = MulCol(o->Rot(), e);
    o->AddForce(e);
}
