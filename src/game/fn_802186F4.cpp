#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct Actor { char p0[0x34]; Vec3f pos; F32 rot[9]; Vec3f vel; };
struct ChaseCamera {
    char p0[0x10];
    Vec3f eye, wantedEye, look;
    GP(Actor) target;
    F32 closest, minDist, maxDist, fullSpeed, eyeHeight, lookHeight;
    char view[0x30];
};
extern "C" {
extern Vec3f lbl_803D6148;
void fn_8021428C(void*, Vec3f*, Vec3f*, void*);  // in a1=3 a2=3
}
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// Keeps the camera between the minimum and the speed dependent maximum distance from the target.
extern "C" void fn_802186F4(ChaseCamera* o, void* out)
{
    if (!o->target) return;
    Vec3f p = o->target->pos;
    AddY(p, o->eyeHeight);
    Vec3f d = o->eye;
    d -= p;
    float len = d.Length();
    float speed = o->target->vel.Length();
    float t;
    if (!(speed <= o->fullSpeed)) t = 1.0f;
    else t = speed / o->fullSpeed;
    float dist = o->maxDist - o->minDist;
    dist = dist * t + o->minDist;
    if (!(len <= dist)) {
        NormFast(d);
        d *= dist;
        o->eye = d + p;
    } else if (!(len >= o->closest)) {
        NormFast(d);
        d *= o->closest;
        o->eye = d + p;
    }
    Vec3f look = o->target->pos;
    AddY(look, o->lookHeight);
    o->wantedEye = o->eye;
    o->look = look;
    fn_8021428C(o->view, &look, &lbl_803D6148, out);
}
