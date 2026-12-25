#include "port/types.h"
#include "math/vec.h"
extern "C" char lbl_8037E7E8[];   // vtable of PathFollower
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct PathFollower {
    S32 owner, path, target, helper;   // 0x00
    S32 f10, f14;
    char p18[4];
    F32 t;                             // 0x1c
    char p20[4];
    F32 speed, wantSpeed, maxSpeed;    // 0x24
    F32 accel, radius;                 // 0x30
    Vec3f dir, pos, off;               // 0x38
    F32 f5c;
    char p60[4];
    F32 f64;
    char p68[8];
    F32 f70;
    S32 f74, f78, f7c, f80, f84, f88, f8c, f90, f94, f98, f9c;
    GP(char) vt;                       // 0xa0
};
// Constructor: clears the fields and sets the defaults.
extern "C" PathFollower* fn_801FCE74(PathFollower* o)
{
    o->vt = lbl_8037E7E8;
    o->owner = 0;
    o->path = 0;
    o->target = 0;
    o->helper = 0;
    o->f10 = 0;
    o->f14 = 0;
    o->t = 0.0f;
    o->speed = 0.0f;
    o->f78 = 0;
    o->f7c = 0;
    o->f80 = 0;
    o->f84 = 1;
    o->f88 = 1;
    o->f9c = 1;
    o->f8c = 0;
    o->f90 = 0;
    o->f94 = 0;
    o->f98 = 0;
    Zero(o->off);
    o->f5c = 1.0f;
    o->maxSpeed = 1.0f;
    o->wantSpeed = 1.0f;
    o->speed = 1.0f;
    o->accel = 1.0f;
    o->radius = 1.0f;
    o->f74 = 0;
    o->f64 = 0.0f;
    o->f70 = 0.0f;
    Zero(o->pos);
    Zero(o->dir);
    return o;
}
