#include "port/types.h"
#include "math/vec.h"
// One end of a sprung bridge. Every F32 pair holds the values of the two sides.
struct Joint {
    Vec3f a, b, c, d;
    F32 swingRest[2], twistRest[2];
    F32 swing[2], swingVel[2], twist[2], twistVel[2];
    F32 swingGoal[2], twistGoal[2];
    F32 oldSwing[2], oldSwingVel[2], oldTwist[2], oldTwistVel[2];
};
struct Dangle {
    char p0[0x40c];
    F32 along;                 // 0..1: load position along the bridge
    char p410[0x448 - 0x410];
    Joint joints[2];
    char p568[0x580 - 0x568];
    F32 sagBias, stiffness;
    char p588[0x768 - 0x588];
    U32 flags;
};
extern "C" {
extern const F32 lbl_80406F88;           // degrees to radians
extern F32 lbl_803A0DB4[11];             // sag angle (degrees) by load position, steps of 0.1
extern F32 lbl_803A0DE0[10];             // stiffness by load position, steps of 0.1
extern Vec3f lbl_803C6074;               // offset of the load from the bridge's axis
void fn_800A4A98(Dangle*, Vec3f*);
}
static inline float Max(float a, float b) { if (a > b) return a; return b; }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline float LenXZ(const Vec3f& v) { return sqrtf(v.x * v.x + v.z * v.z); }
// Piecewise linear table lookup at t (step 0.1); beyond the last interval the last entry.
static inline float Lerp(float t, int i, int k, float a, float b)
{
    float x0 = (float)i * 0.1f;
    return (t - x0) / ((float)k * 0.1f - x0) * (b - a) + a;
}
static inline float SagAngle(float t)
{
    int i = (int)(t * 10.0f);
    if (i > 9)
        return lbl_803A0DB4[10];
    int k = i + 1;
    return Lerp(t, i, k, lbl_803A0DB4[i], lbl_803A0DB4[k]);
}
// Sprung bridge targets from the load position: sag angles and stiffnesses of the two sides, copied to the other
// end; a load away from the ends also adds a twist from its distance to the axis.
extern "C" void fn_800A4D44(Dangle* p, Vec3f* load)
{
    fn_800A4A98(p, load);
    for (int i = 0; i < 2; i++) {
        float t = i == 0 ? p->along : 1.0f - p->along;
        float sag = SagAngle(t) + p->sagBias;
        if (i == 0)
            p->joints[0].swingGoal[0] = sag * lbl_80406F88 + p->joints[0].swingRest[0];
        else
            p->joints[0].swingGoal[1] = p->joints[0].swingRest[1] - sag * lbl_80406F88;
        int n = (int)(t * 10.0f);
        if (n > 8)
            p->joints[0].twistGoal[i] = lbl_803A0DE0[9];
        else {
            int k = n + 1;
            p->joints[0].twistGoal[i] = Lerp(t, n, k, lbl_803A0DE0[n], lbl_803A0DE0[k]);
        }
        p->joints[0].twistGoal[i] *= p->stiffness;
        p->joints[0].twistGoal[i] *= p->joints[0].twistRest[i];
    }
    p->joints[1].swingGoal[0] = p->joints[0].swingGoal[0];
    p->joints[1].swingGoal[1] = p->joints[0].swingGoal[1];
    p->joints[1].twistGoal[0] = p->joints[0].twistGoal[0];
    p->joints[1].twistGoal[1] = p->joints[0].twistGoal[1];
    float u = p->along;
    if (u > 0.5f)
        u = 1.0f - u;
    u -= 0.1f;
    u = Max(u, 0.0f);
    if (u != 0.0f) {
        float k = LenXZ(lbl_803C6074) * 0.8f;
        k = Min(k, 1.0f);
        float a = k * 2.5f, b = lbl_80406F88 * 3.0f;
        k = u * a * b;
        if (!(p->flags & 0x20000000))
            k = -k;
        p->joints[0].swingGoal[0] += k;
        p->joints[0].swingGoal[1] -= k;
        p->joints[1].swingGoal[0] -= k;
        p->joints[1].swingGoal[1] += k;
    }
}
