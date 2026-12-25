// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=10.0/0.0/200.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=10.0/0.0/50.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=-10.0/0.0/102.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0x3f800000,a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0xbf800000 PPC_RETFSEQ=fn_802AB6B8=-10.0/0.0/102.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=0.1/0.05/0.013
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0x40000000,0x9260003c=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=0.1/0.05/0.01
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=0.0/0.0/0.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=-1.0/0.0/0.0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600038=0,0x92600034=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=1.0/0.0/0.0
#include "math/vec.h"
struct Actor {
    char p0[0x34];
    Vec3f pos;
};
struct Script { char p0[0xc8]; GP(Actor) self; };
extern "C" {
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88;   // pi, 2 pi, one degree
Actor* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
void fn_802AB564(void*, void*, int);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
}
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
static inline float AngleXZ(const Vec3f& a, const Vec3f& b) { return Atan2(a.x - b.x, a.z - b.z); }
static inline float Along(float from, float len, float dir) { return from + len * dir; }

// Script: next point for the caller to reach the far side of object arg0 while going around the
// circle (centre arg1/arg2, squared radius arg3). Returns x, z, and whether the point is final.
extern "C" void fn_80009FD4(Script* a, void* b) {
    Actor* o = fn_802AB650(a, b);
    Vec3f c;
    Zero(c);
    Vec3f& rc = c;
    rc.x = fn_802AB6B8(a, b);
    rc.z = fn_802AB6B8(a, b);
    float r2 = fn_802AB6B8(a, b);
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
        fn_802AB5A4(a, b, p.x);
        fn_802AB5A4(a, b, p.z);
        fn_802AB564(a, b, 1);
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
            float in = fn_8018CF54(r2) - fn_8018CF54(sd);
            float all = fn_8018CF54(pd) - fn_8018CF54(sd);
            float t = in / all;
            t *= 0.95f;
            p = self->pos + (p - self->pos) * t;
        } else {
            p = self->pos;
            final = 0;
        }
    } else {
        // walk around the circle by a fixed arc length
        float R = fn_8018CF54(sd);
        float step = lbl_80406F6C * (2.0f / ((lbl_80406F68 + lbl_80406F68) * R));
        const Vec3f& from = o->pos;
        const Vec3f& centre = c;
        float ang = Atan2(from.x - centre.x, from.z - centre.z);
        if (da >= 0.0f) ang -= step;
        else ang += step;
        float cx = c.x;
        p.x = Along(cx, R, fn_8018D424(ang) * 0.95f);
        float cz = centre.z;
        p.z = Along(cz, R, fn_8018D25C(ang) * 0.95f);
    }
    fn_802AB5A4(a, b, p.x);
    fn_802AB5A4(a, b, p.z);
    fn_802AB564(a, b, final);
}
