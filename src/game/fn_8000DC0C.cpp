#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700020=0,0x92700024=0x2222 PPC_RET=fn_802AB650=1 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700020=0,0x92700024=0x2222 PPC_RET=fn_802AB650=1 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x94=0x41200000
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700020=0,0x92700024=0x2222 PPC_RET=fn_802AB650=1 PPC_AFTER=fn_8021D378:a2+0x14=0x92a00000;fn_8021D378:a4+0x94=0xc1200000 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700020=0,0x92700024=0x2222,0x92500084=0x92800000,0x92800104=0x20 PPC_RET=fn_802AB650=1 PPC_AFTER=fn_8021D378:a2+0x14=0
// ppcdiff-run: PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700020=0,0x92700024=0x2222,0x92500084=0x92800000,0x92800104=0 PPC_RET=fn_802AB650=1 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0 PPC_RET=fn_802AB650=1
// ppcdiff-run: PPC_RET=fn_802AB650=0
// ppcdiff: vfill=3
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/rayquery.h"
extern "C" {
extern F32 lbl_80406F68;
extern char lbl_80345B78[];
int fn_802AB650(void*, void*);
char* fn_802ABAD4(void*, void*, const char*);       // object script variable
void fn_802AB5A4(void*, void*, float);
float fn_8018C24C(float, float);
void fn_80205680(void*, float);
}
struct Path {
    char pad[0x14];
    virtual void p0();
    virtual Vec3f Point(float t);        // +0x10
    virtual Vec3f Tangent(float t);      // +0x18
    virtual float Nearest(Vec3f* p);     // +0x20
};
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Script (mode arg0 == 1): head the caller (falling at 3 units/tick) towards the point on its path
// 10 units past the object in the script variable, dropped onto the ground. Returns (0, 0).
extern "C" void fn_8000DC0C(char* a, void* b) {
    int mode = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    if (mode == 1) {
        char* obj = fn_802ABAD4(a, b, lbl_80345B78);
        Path* path = F(Path*, self, 0x410);
        if (!path) {
            Vec3f v(4.0f, -3.0f, 0.0f);
            F(Vec3f, self, 0x64) = v;
            fn_80205680(self, Atan2(v.x, v.z));
        } else {
            Vec3f p = F(Vec3f, obj, 0x34);
            float t = path->Nearest(&p);
            if (F(unsigned, F(char*, self, 0x80), 0x104) & 0x20) t -= 10.0f;
            else t += 10.0f;
            p = path->Point(t);
            RayQuery rq;
            RayQueryInit(&rq, Vec3f(p.x, p.y + 0.25f, p.z), -1.0f, 0.0f);
            if (RayQueryCast(&rq)) p.y = RayQueryHit(&rq).y;
            Vec3f d = p - F(Vec3f, self, 0x34);
            d.Normalize();
            if (!(d.y < 0.0f)) {
                d.y = -3.0f;
            } else {
                d *= -3.0f / d.y;
            }
            F(Vec3f, self, 0x64) = d;
            fn_80205680(self, Atan2(d.x, d.z));
            fn_80004020(&rq, 2);
        }
    }
    fn_802AB5A4(a, b, 0.0f);
    fn_802AB5A4(a, b, 0.0f);
}
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92500410=0x92600000,0x92600014=0x92610000,0x92610014=0x1111,0x9261001c=0x2222,0x92610024=0x3333,0x92500080=0x92510000,0x92700034=0x3f800000,0x92700038=0,0x9270003c=0 PPC_RET=fn_802AB650=1,fn_802ABAD4=0x92700000,0x92510104=0 PPC_AFTER=V@00001111:a1+0=0;V@00001111:a1+4=0x40a00000;V@00001111:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92500410=0x92600000,0x92600014=0x92610000,0x92610014=0x1111,0x9261001c=0x2222,0x92610024=0x3333,0x92500080=0x92510000,0x92700034=0x3f800000,0x92700038=0,0x9270003c=0 PPC_RET=fn_802AB650=1,fn_802ABAD4=0x92700000,0x92510104=0x20 PPC_AFTER=V@00001111:a1+0=0;V@00001111:a1+4=0xc0a00000;V@00001111:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92500410=0x92600000,0x92600014=0x92610000,0x92610014=0x1111,0x9261001c=0x2222,0x92610024=0x3333,0x92500080=0x92510000,0x92700034=0x3f800000,0x92700038=0,0x9270003c=0 PPC_RET=fn_802AB650=1,fn_802ABAD4=0x92700000,0x92510104=0 PPC_AFTER=V@00001111:a1+0=0x3f800000;V@00001111:a1+4=0xc0a00000;V@00001111:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92500410=0x92600000,0x92600014=0x92610000,0x92610014=0x1111,0x9261001c=0x2222,0x92610024=0x3333,0x92500080=0x92510000,0x92700034=0x3f800000,0x92700038=0,0x9270003c=0 PPC_RET=fn_802AB650=1,fn_802ABAD4=0x92700000,0x92510104=0x20 PPC_AFTER=V@00001111:a1+0=0xbf800000;V@00001111:a1+4=0xc0a00000;V@00001111:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0 PPC_RET=fn_802AB650=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000 PPC_RET=fn_802AB650=0
