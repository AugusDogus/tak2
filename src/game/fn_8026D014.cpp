// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x4e6e6b28,0x92000004=0x3f800000,0x92000008=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0xce6e6b28,0x92000008=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x4e6e6b28
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DF2C=0
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DF2C=1
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DF2C=2
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DF2C=0
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DF2C=1
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DF2C=2
// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_8026BB24=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// out a2=3
#include "math/vec.h"
struct Segment { S32 a, b; Vec3f dir; F32 length, start; };
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
struct Path {
    S32 f0;
    GP(char) name;
    F32 length;
    U32 flags;
    S32 f10;
    GP(char) vt;
    S32 pointCount;
    GP(Vec3f) points;
    S32 segmentCount;
    GP(Segment) segments;
    F32 f28, f2c;
    Vec3f pos;
    F32 dist, along, t;
    S32 prev, cur, f50;
    Segment& Seg(int i) { return segments[i]; }
};
extern "C" {
extern GP(void) lbl_804057B0;
void fn_801B77D8(const char*, ...);
void fn_801BCD70(void*);
void fn_801BCE44(void*);
int fn_8026DF2C(Path*, Vec3f*);
int fn_8026BB24(Path*);
float fn_8026BBA8(Path*, Vec3f*, int, int, F32*);
}
// out a2=3
extern "C" float fn_8026D014(Path* o, Vec3f* in)
{
    if (in->x < -1000000.0f || in->x > 1000000.0f || in->y < -1000000.0f || in->y > 1000000.0f || in->z < -1000000.0f || in->y > 1000000.0f) {
        fn_801B77D8("WARNING: Bike in boonies (%5g, %5g, %5g), warping to (%5g, %5g, %5g)\n", in->x, in->y, in->z, o->points->x, o->points->y, o->points->z);
        *in = *o->points;
    }
    fn_801BCD70(lbl_804057B0);
    Vec3f& pos = o->pos;
    if (pos.x != in->x || pos.y != in->y || pos.z != in->z) {
        Vec3f p = *in;
        int cur = fn_8026DF2C(o, &p);
        int near = cur;
        int prev;
        if (fn_8026BB24(o)) {
            if (cur == 0) prev = o->segmentCount - 1;
            else prev = cur - 1;
        } else if (cur == 0) {
            prev = 0;
        } else if (cur == o->segmentCount) {
            cur = cur - 1;
            prev = near - 1;
        } else {
            prev = cur - 1;
        }
        F32 t1, t2;
        int a1 = o->segments[prev].a, b1 = o->segments[prev].b;
        int a2 = o->segments[cur].a, b2 = o->segments[cur].b;
        float d1 = fn_8026BBA8(o, in, a1, b1, &t1);
        float d2 = fn_8026BBA8(o, in, a2, b2, &t2);
        float dist, t;
        int seg;
        if (!(d1 >= d2)) {
            dist = d1;
            t = t1;
            seg = prev;
        } else {
            dist = d2;
            t = t2;
            seg = cur;
        }
        t = Min(1.0f, t);
        t = Max(0.0f, t);
        o->pos = *in;
        o->dist = dist;
        dist = t * o->Seg(seg).length + o->Seg(seg).start;
        o->t = t;
        o->along = dist;
        o->prev = prev;
        o->cur = cur;
    }
    fn_801BCE44(lbl_804057B0);
    return o->along;
}
