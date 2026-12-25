// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x4e6e6b28,0x92000004=0x3f800000,0x92000008=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0xce6e6b28,0x92000008=0x3f800000
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x4e6e6b28
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DFC0=0
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DFC0=1
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=0,fn_8026DFC0=2
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DFC0=0
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DFC0=1
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000 PPC_RET=fn_8026BB24=1,fn_8026DFC0=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_8026DFC0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// out a2=3
#include "port/types.h"
#include "math/vec.h"
static inline int Differs(const Vec3f& a, const Vec3f& b) { return a.x != b.x || a.y != b.y || a.z != b.z; }
struct Segment {
    GP(Vec3f) a;
    GP(Vec3f) b;
    Vec3f dir;
    F32 length;
    F32 start;
};
struct Path {
    char pad0[0x18];
    S32 pointCount;
    GP(Vec3f) points;
    S32 segmentCount;
    GP(Segment) segments;
    char pad28[8];
    Vec3f lastPos;
    F32 dist;
    F32 t;
    F32 segT;
    S32 prev;
    S32 next;
};
extern "C" {
extern GP(void) lbl_804057B0;
void fn_801B77D8(const char*, ...);
void fn_801BCD70(void*);
void fn_801BCE44(void*);
int fn_8026DFC0(Path*, Vec3f*, int, float);
int fn_8026BB24(Path*);
float fn_8026BBA8(Path*, Vec3f*, Vec3f*, Vec3f*, F32*);
}
extern "C" float fn_8026D28C(Path* o, Vec3f* in, float lim, int mode)
{
    if (in->x < -1000000.0f || in->x > 1000000.0f || in->y < -1000000.0f || in->y > 1000000.0f || in->z < -1000000.0f || in->y > 1000000.0f) {
        fn_801B77D8("WARNING: Bike in boonies (%5g, %5g, %5g), warping to (%5g, %5g, %5g)\n", in->x, in->y, in->z, o->points[0].x, o->points[0].y, o->points[0].z);
        *in = o->points[0];
    }
    fn_801BCD70(lbl_804057B0);
    Vec3f* last = &o->lastPos;
    if (last->x != in->x || last->y != in->y || last->z != in->z) {
        PORT_TEMP0(Vec3f, cp); cp = *in;
        int next = fn_8026DFC0(o, &cp, mode, lim);
        int orig = next;
        int prev;
        if (fn_8026BB24(o)) {
            if (next == 0) prev = o->segmentCount - 1;
            else prev = next - 1;
        } else {
            if (next == 0) prev = 0;
            else if (next == o->segmentCount) {
                next--;
                prev = orig - 1;
            } else prev = next - 1;
        }
        PORT_TEMP0(F32, t1);
        PORT_TEMP0(F32, t2);
        Vec3f* a1 = o->segments[prev].a;
        Vec3f* b1 = o->segments[prev].b;
        Vec3f* a2 = o->segments[next].a;
        Vec3f* b2 = o->segments[next].b;
        float d1 = fn_8026BBA8(o, in, a1, b1, &t1);
        float d2 = fn_8026BBA8(o, in, a2, b2, &t2);
        float best, t;
        int sel;
        if (!(d1 >= d2)) {
            best = d1;
            t = t1;
            sel = prev;
        } else {
            best = d2;
            t = t2;
            sel = next;
        }
        o->lastPos = *in;
        o->dist = best;
        Segment* s = o->segments + sel;
        best = t * s->length + s->start;
        o->t = best;
        o->segT = t;
        o->prev = prev;
        o->next = next;
    }
    fn_801BCE44(lbl_804057B0);
    return o->t;
}
