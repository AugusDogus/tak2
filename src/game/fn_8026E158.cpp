// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
struct Segment {
    GP(Vec3f) a;
    GP(Vec3f) b;
    Vec3f dir;
    F32 length;
    F32 start;
};
struct Path {
    char pad0[8];
    F32 length;
    char padc[0xc];
    S32 pointCount;
    GP(Vec3f) points;
    S32 segmentCount;
    GP(Segment) segments;
};
extern "C" int fn_8026BB24(Path*);
extern "C" void fn_8026E158(Path* o)
{
    int i;
    if (fn_8026BB24(o)) {
        for (i = 0; i < o->segmentCount - 1; i++) {
            o->segments[i].a = &o->points[i];
            o->segments[i].b = &o->points[i + 1];
        }
        o->segments[o->segmentCount - 1].a = &o->points[o->pointCount - 1];
        o->segments[o->segmentCount - 1].b = &o->points[0];
    } else {
        for (i = 0; i < o->segmentCount; i++) {
            o->segments[i].a = &o->points[i];
            o->segments[i].b = &o->points[i + 1];
        }
    }
    o->length = 0.0f;
    for (i = 0; i < o->segmentCount; i++) {
        Vec3f d = *o->segments[i].b - *o->segments[i].a;
        o->segments[i].length = d.Length();
        o->length += o->segments[i].length;
        float len = o->segments[i].length;
        if (len != 0.0f) {
            len = 1.0f / len;
            d *= len;
        }
        o->segments[i].dir = d;
    }
    float acc = 0.0f;
    for (i = 0; i < o->segmentCount; i++) {
        o->segments[i].start = acc;
        acc += o->segments[i].length;
    }
}
