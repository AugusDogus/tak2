#include "math/vec.h"
struct Actor {
    char p0[0x34];
    Vec3f pos;
};
struct Script { char p0[0xc8]; GP(Actor) self; };
extern "C" {
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88;   // pi, 2 pi, one degree
Actor* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
void ts_PushInt(void*, void*, int);
float atan2f(float, float);
float sinf(float);
float cosf(float);
}
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
static inline float AngleXZ(const Vec3f& a, const Vec3f& b) { return Atan2(a.x - b.x, a.z - b.z); }
static inline float Along(float from, float len, float dir) { return from + len * dir; }

// Script: next point for the caller to reach the far side of object arg0 while going around the
// circle (centre arg1/arg2, squared radius arg3). Returns x, z, and whether the point is final.
extern "C" void Boar__GetHitMoveToPos(Script* a, void* b) {
    Actor* o = ts_PopInt(a, b);
    Vec3f c;
    Zero(c);
    Vec3f& rc = c;
    rc.x = ts_PopFloat(a, b);
    rc.z = ts_PopFloat(a, b);
    float r2 = ts_PopFloat(a, b);
    Actor* self = a->self;
    // point just behind the object, away from the caller
    Vec3f d = self->pos - o->pos;
    d.Normalize();
    d *= 2.0f;
    Vec3f p = o->pos + d;
    int final = 1;
    float pd = LenSqXZ(p - c);
    float sd = LenSqXZ(self->pos - c);
    if (pd < r2 || !(pd >= sd)) {
        ts_PushFloat(a, b, p.x);
        ts_PushFloat(a, b, p.z);
        ts_PushInt(a, b, 1);
        return;
    }
    float oa = AngleXZ(self->pos, o->pos);
    float da = AngleXZ(self->pos, c) - oa;
    if (da > 1000.0f || !(da >= -1000.0f)) da = 0.0f;
    while (da < -lbl_80406F68) da += lbl_80406F6C;
    while (da > lbl_80406F68) da -= lbl_80406F6C;
    if (!(__builtin_fabsf(da) >= lbl_80406F88 * 30.0f)) {
        if (!(sd >= r2)) {
            // inside the circle: go to where the line to p leaves it
            float in = sqrtf(r2) - sqrtf(sd);
            float all = sqrtf(pd) - sqrtf(sd);
            float t = in / all;
            t *= 0.95f;
            p = self->pos + (p - self->pos) * t;
        } else {
            p = self->pos;
            final = 0;
        }
    } else {
        // walk around the circle by a fixed arc length
        float R = sqrtf(sd);
        float step = lbl_80406F6C * (2.0f / ((lbl_80406F68 + lbl_80406F68) * R));
        const Vec3f& from = o->pos;
        const Vec3f& centre = c;
        float ang = Atan2(from.x - centre.x, from.z - centre.z);
        if (da >= 0.0f) ang -= step;
        else ang += step;
        float cx = c.x;
        p.x = Along(cx, R, sinf(ang) * 0.95f);
        float cz = centre.z;
        p.z = Along(cz, R, cosf(ang) * 0.95f);
    }
    ts_PushFloat(a, b, p.x);
    ts_PushFloat(a, b, p.z);
    ts_PushInt(a, b, final);
}
