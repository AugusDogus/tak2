// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,f1=0.5,f2=0.0167 PPC_POKE=0x92000004=1,0x92000008=0,0x92000018=0x3f800000,0x9200001c=0x40000000,0x92000020=0x3f800000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x40400000,0x92000024=0xc11ccccd,0x92000028=0x3f000000,0x9200002c=0x3f800000,0x92000030=0x40e00000,0x92000034=0x41000000,0x92000038=0x41100000,0x92100000=0x3f000000,0x92100004=0x3fc00000,0x92100008=0x40200000,0x92200000=0x3f800000,0x92200004=0x3e800000,0x92200008=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,f1=0.5,f2=0.0167 PPC_POKE=0x92000004=0,0x92000008=0,0x92000018=0x40400000,0x9200001c=0x40000000,0x92000020=0x40800000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x40400000,0x92000024=0xc11ccccd,0x92000028=0x3f000000,0x9200002c=0x3f800000,0x92000030=0x40e00000,0x92000034=0x41000000,0x92000038=0x41100000,0x92100000=0x3f000000,0x92100004=0x3fc00000,0x92100008=0x40200000,0x92200000=0x3f800000,0x92200004=0x3e800000,0x92200008=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,f1=0.0,f2=0.0167 PPC_POKE=0x92000004=0,0x92000008=0,0x92000018=0x40400000,0x9200001c=0x40000000,0x92000020=0x40800000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x40400000,0x92000024=0xc11ccccd,0x92000028=0x3f000000,0x9200002c=0x3f800000,0x92000030=0x40e00000,0x92000034=0x41000000,0x92000038=0x41100000,0x92100000=0x3f000000,0x92100004=0x3fc00000,0x92100008=0x40200000,0x92200000=0x40400000,0x92200004=0x3e800000,0x92200008=0x40800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,f1=0.5,f2=0.0167 PPC_POKE=0x92000004=0,0x92000008=1,0x92000018=0x40400000,0x9200001c=0x40000000,0x92000020=0x40800000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x40400000,0x92000024=0xc11ccccd,0x92000028=0x3f000000,0x9200002c=0x3ecccccd,0x92000030=0x40e00000,0x92000034=0x41000000,0x92000038=0x41100000,0x92100000=0x3f000000,0x92100004=0x3fc00000,0x92100008=0x40200000,0x92200000=0x40400000,0x92200004=0x3e800000,0x92200008=0x40800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,f1=0.5,f2=0.0167 PPC_POKE=0x92000004=0,0x92000008=1,0x92000018=0x40400000,0x9200001c=0x40000000,0x92000020=0x40800000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x40400000,0x92000024=0xc11ccccd,0x92000028=0x3f000000,0x9200002c=0x40000000,0x92000030=0x40e00000,0x92000034=0x41000000,0x92000038=0x41100000,0x92100000=0x3f000000,0x92100004=0x3fc00000,0x92100008=0x40200000,0x92200000=0x40400000,0x92200004=0x3e800000,0x92200008=0x3f800000
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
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
extern "C" void fn_801B69C4(Ballistic *path, Vec3f *pos, Vec3f *vel, float drag, float dt) {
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
