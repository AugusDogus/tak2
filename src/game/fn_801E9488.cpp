#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run:  PPC_ARGS=a1=0x92500000,f1=2.0,f2=1.0 PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500058=0x3f800000,0x9250005c=0,0x92500060=0,0x92500034=0,0x92500038=0x3f800000,0x9250003c=0,0x925002a0=0x0
// ppcdiff-run:  PPC_ARGS=a1=0x92500000,f1=-1.5,f2=0.5 PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500058=0x3f800000,0x9250005c=0,0x92500060=0,0x92500034=0,0x92500038=0x3f800000,0x9250003c=0,0x925002a0=0x3dcccccd
// ppcdiff-run:  PPC_ARGS=a1=0x92500000,f1=0.0,f2=0.0 PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500058=0x3f800000,0x9250005c=0,0x92500060=0,0x92500034=0,0x92500038=0x3f800000,0x9250003c=0,0x925002a0=0x0
// ppcdiff-run: PPC_SANE=1 PPC_ARGS=a1=0x92500000,f1=3.0,f2=3.0 PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500058=0x3f800000,0x9250005c=0,0x92500060=0,0x92500034=0,0x92500038=0x3f800000,0x9250003c=0,0x925002a0=0xbe99999a
// ppcdiff-run:  PPC_ARGS=a1=0x92500000,f1=1.0,f2=0.0 PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500058=0x3f800000,0x9250005c=0,0x92500060=0,0x92500034=0,0x92500038=0x3f800000,0x9250003c=0,0x925002a0=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000,f1=0.5,f2=-2.0 PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92500058=0x3f800000,0x9250005c=0,0x92500060=0,0x92500034=0,0x92500038=0x3f800000,0x9250003c=0,0x925002a0=0x3f333333
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
#include "math/vec.h"
#include "game/rayquery.h"
#include "game/segquery.h"
#include "game/qexclude.h"
extern "C" {
extern S32 lbl_80405BD8;
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88;   // pi, 2pi, degree
float fn_8018C24C(float, float);                         // atan2f(y, x)
void fn_80205600(void*, float);                          // set pitch
}
struct V3 { F32 x, y, z; };
static inline float Atan2s(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!OLe(y, 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float WrapSane(float a) {
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f)) a = 0.0f;
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}

// Script: tilt the caller to follow the ground: cast two downward rays ahead (at distances a and b along its forward axis), take the
// slope between the two hit heights, blend 0.2 of the angle error into the pitch at +0x2a0 and, if it stays within 20 degrees, set it.
extern "C" void fn_801E9488(char* self, float a, float b) {
    SegPoolReset();
    PORT_TEMP0(RayQuery, rq);
    char* Q = (char*)&rq;
    char* R = Q + 0x5c;
    PORT_TEMP0(V3, fwd);
    fwd.x = F(float, self, 0x58); fwd.y = F(float, self, 0x5c); fwd.z = F(float, self, 0x60);
    PORT_TEMP0(V3, p1);
    p1.x = fwd.x * a; p1.y = fwd.y * a; p1.z = fwd.z * a;
    F32* pos = (F32*)(self + 0x34);
    RayQueryInit(&rq, Vec3f(pos[0] + p1.x, (pos[1] + p1.y) + 1.0f, pos[2] + p1.z), -1.0f, 0.0f, 0);
    F(int, Q, 0x14) = lbl_80405BEC;
    F(int, Q, 0x1c) = lbl_80405BD8;
    QueryExclude(Q, self);
    if (!SegQueryCast(&rq)) { fn_80004020(&rq, 2); return; }
    float y1 = F(float, R, 0x38);
    PORT_TEMP0(V3, p2);
    p2.x = fwd.x * b; p2.y = fwd.y * b; p2.z = fwd.z * b;
    F(Vec3f, R, 0x04) = Vec3f(pos[0] + p2.x, (pos[1] + p2.y) + 1.0f, pos[2] + p2.z);
    if (!SegQueryCast(&rq)) { fn_80004020(&rq, 2); return; }
    float y2 = F(float, R, 0x38);
    float run = __builtin_fabsf(a) + __builtin_fabsf(b);
    float old = F(float, self, 0x2a0);
    float cur = Atan2s(y2 - y1, run) - old;
    float nw = WrapSane(cur) * 0.2f + old;
    float t = WrapSane(-nw);
    if (OLe(__builtin_fabsf(t), lbl_80406F88 * 20.0f)) fn_80205600(self, nw);
    fn_80004020(&rq, 2);
}
