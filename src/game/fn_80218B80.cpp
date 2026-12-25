#include "port/types.h"
#include "math/vec.h"
struct Rot {
    F32 m[9];
    void GetAxis(int i, Vec3f& v) const {
        switch (i) {
        case 0:
        default: v.Set(m[0], m[1], m[2]); break;
        case 1: v.Set(m[3], m[4], m[5]); break;
        case 2: v.Set(m[6], m[7], m[8]); break;
        }
    }
};
struct Actor { char p0[0x34]; Vec3f pos; Rot rot; Vec3f vel; };
struct ChaseCamera {
    char p0[0x10];
    Vec3f eye, wantedEye, look;
    GP(Actor) target;
    S32 f38;
    F32 minDist, maxDist, fullSpeed, eyeHeight, lookHeight;
};
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
static inline float Dist(float lo, float hi, float t) { return (hi - lo) * t + lo; }
// Places the camera beside or behind the target, further away the faster it moves.
extern "C" void fn_80218B80(ChaseCamera* o, int side)
{
    if (!o->target) return;
    Vec3f p = o->target->pos;
    AddY(p, o->eyeHeight);
    Vec3f dir;
    o->target->rot.GetAxis((side < 0 ? -side : side) - 1, dir);
    if (side > 0) Flip(dir);
    float speed = o->target->vel.Length();
    float t;
    if (!(speed <= o->fullSpeed)) t = 1.0f;
    else t = speed / o->fullSpeed;
    o->eye = p + dir * Dist(o->minDist, o->maxDist, t);
    o->wantedEye = o->eye;
    o->look = o->target->pos;
    AddY(o->look, o->lookHeight);
}
