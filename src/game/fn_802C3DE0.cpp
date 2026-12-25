// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    F32 unk0;
    F32 unk4;
    F32 fx;
    F32 unkC;
    F32 fz;
    F32 radius;
} ZoneSphere;

typedef struct {
    F32 minX;
    F32 minZ;
    F32 maxX;
    F32 maxZ;
} BoundsXZ;

BoundsXZ *ZoneSphere__GetBoundsXZ(BoundsXZ *out, ZoneSphere *in) {
    BoundsXZ *o;
    float rad;
    float zzx;
    float aaa;
    float r;
    float subZ;
    float subX;
    float addX;
    float addZ;
    rad = in->radius;
    o = out;
    zzx = in->fx;
    aaa = in->fz;
    r = rad * 1.4142f;
    subX = zzx - r;
    subZ = aaa - r;
    addX = zzx + r;
    addZ = aaa + r;
    o->minZ = subZ;
    o->minX = subX;
    o->maxX = addX;
    o->maxZ = addZ;
    return out;
}
}
