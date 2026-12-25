// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    F32 x;
    F32 y;
    F32 z;
} Vec3f;
typedef struct {
    S32 unk0;
    S32 unk4;
    S32 unk8;
    F32 fC;
    F32 f10;
    F32 f14;
    F32 f18;
    F32 f1C;
    F32 f20;
    F32 f24;
    F32 f28;
    F32 f2C;
    F32 f30;
    F32 f34;
    F32 f38;
} Ballistic;
}
// Advance the projectile record s by dt: updates *pos and *vel (with optional drag).
extern "C" void MathUtil__AdvanceBallisticPath(Ballistic *path, Vec3f *pos, Vec3f *vel, float drag, float dt) {
    float t;
    float vzRef;
    F32 *p;
    F32 *saved;
    F32 *q;
    S32 *wp;
    int xw;
    int yw;
    int zw;
    if (path->unk4 != 0) {
        return;
    }
    if (path->unk8 != 0) {
        drag = 0.0f;
    }
    if (drag != 0.0f) {
        vel->x -= vel->x * drag * dt;
        vel->z -= vel->z * drag * dt;
    }
    t = path->f28 + dt;
    if (vel->x != path->f18) {
        pos->x += vel->x * dt;
    } else {
        pos->x = (path->f18 * t) + path->fC;
    }
    p = &path->f18;
    vzRef = p[2];
    saved = p;
    if (vel->z != vzRef) {
        q = &path->fC;
        pos->z += vel->z * dt;
    } else {
        p = &path->fC;
        pos->z = (vzRef * t) + p[2];
        q = p;
    }
    vel->y = (path->f24 * t) + saved[1];
    {
        float q1 = q[1];
        float s1 = saved[1];
        pos->y = (path->f24 * t * t * 0.5f) + (s1 * t + q1);
    }
    if (path->unk8 == 0) {
        return;
    }
    if (t < path->f2C) {
        return;
    }
    wp = (S32*)&path->f30;
    xw = *(S32*)&path->f30;
    yw = wp[1];
    zw = wp[2];
    ((S32*)pos)[0] = xw;
    ((S32*)pos)[1] = yw;
    ((S32*)pos)[2] = zw;
}
