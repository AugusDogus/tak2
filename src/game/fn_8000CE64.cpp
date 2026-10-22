// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_RETF=fn_801B6C44=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_RETFSEQ=fn_802AB6B8=100/100/0.000001
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x9250025c=1,0x92500034=0,0x92500380=0,0x9250003c=0,0x92500388=0 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x9250025c=1,0x92500034=0,0x92500380=0,0x9250003c=0,0x92500388=0x3f800000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x9250025c=1,0x92500034=0,0x92500380=0,0x9250003c=0,0x92500388=0xbf800000 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x90=0x40000000;fn_8021D378:a4+0x94=0x41200000;fn_8021D378:a4+0x98=0xc0400000 PPC_RETFSEQ=fn_802AB6B8=100/100/0.000001
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/rayquery.h"
extern "C" {
extern float lbl_80406F68;
extern int lbl_80405BCC;
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
float fn_8018C24C(float, float);
float fn_801B6C44(float, float, float, float);      // time to fall from y0 to y1 with vy, gravity
void fn_80205B5C(void*, float, float, float);       // turn to yaw over time
}
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Script: hop away from object arg0, landing within distance sqrt(arg3) of point (arg1, arg2) in
// x/z: sets the caller's velocity (+0x64); if it carries something, turns to face its anchor.
extern "C" void fn_8000CE64(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    Vec3f c;
    c.x = fn_802AB6B8(a, b);
    c.y = 3.39e38f;
    c.z = fn_802AB6B8(a, b);
    float maxDist = fn_8018CF54(fn_802AB6B8(a, b));
    char* self = F(char*, a, 0xc8);
    const Vec3f& pos = F(Vec3f, self, 0x34);

    Vec3f v = pos - F(Vec3f, o, 0x34);
    v.y = 0.0f;
    v.Normalize();
    v *= 0.5f;
    v.y = 5.0f;

    RayQuery rq;
    RayQueryInit(&rq, Vec3f(pos.x, pos.y + 0.25f, pos.z), -1.0f, 0.0f, lbl_80405BCC);
    if (!RayQueryCast(&rq)) {
        fn_80004020(&rq, 2);
        return;
    }
    float t = fn_801B6C44(pos.y, RayQueryHit(&rq).y, v.y, F(float, self, 0x534));
    if (t == 0.0f) {
        fn_80004020(&rq, 2);
        return;
    }
    Vec3f land = pos + v * t;
    float d = fn_8018CF54((land.x - c.x) * (land.x - c.x) + (land.z - c.z) * (land.z - c.z));
    if (!(d <= maxDist)) {
        // pull the landing point back onto the circle
        float d0 = fn_8018CF54((pos.x - c.x) * (pos.x - c.x) + (pos.z - c.z) * (pos.z - c.z));
        float k = 0.0f;
        if (d - d0 != 0.0f) {
            float r = (maxDist - d0) / (d - d0);
            k = 0.0f;
            if (r > 0.0f) k = r;
        }
        land = pos + (land - pos) * k;
        v.x = (land.x - pos.x) / t;
        v.z = (land.z - pos.z) / t;
    }
    F(Vec3f, self, 0x64) = v;
    if (F(int, self, 0x25c))
        fn_80205B5C(self, Atan2(F(float, self, 0x380) - pos.x, F(float, self, 0x388) - pos.z), t, 0.0f);
    fn_80004020(&rq, 2);
}
