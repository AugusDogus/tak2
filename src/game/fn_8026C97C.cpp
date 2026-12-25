// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct Segment { S32 a, b; Vec3f dir; F32 length, start; Segment() {} };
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
};
extern "C" {
extern char lbl_80382EE0[];
extern F32 lbl_803D5768[];
extern F32 lbl_804057B8, lbl_804057BC, lbl_804057C0, lbl_804057C4, lbl_804057C8, lbl_804057CC;
int fn_8026BA3C(Path*, const char*);
int fn_8026BB24(Path*);
void fn_8026E158(Path*);
}
static inline int Round(float f) { return (int)(f + 0.5f); }
static inline float GX(const Vec3f& v) { return v.x; }
static inline float GY(const Vec3f& v) { return v.y; }
static inline float GZ(const Vec3f& v) { return v.z; }
extern "C" Path* fn_8026C97C(Path* o, const char* name, Vec3f* pts, int n, int step, int open)
{
    fn_8026BA3C(o, name);
    o->vt = lbl_80382EE0;
    if (!open) {
        const Vec3f& last = pts[n - 1];
        int x0 = Round(pts->x), y0 = Round(pts->y), z0 = Round(pts->z);
        int x1 = Round(last.x), y1 = Round(last.y), z1 = Round(last.z);
        if (x0 == x1 && y0 == y1 && z0 == z1) o->flags |= 2;
        else o->flags &= ~2;
    } else {
        o->flags &= ~2;
    }
    o->segmentCount = (n - 1) / step;
    if (fn_8026BB24(o)) o->pointCount = o->segmentCount;
    else o->pointCount = o->segmentCount + 1;
    o->points = new Vec3f[o->pointCount];
    o->flags |= 4;
    int i;
    for (i = 0; i < o->pointCount; i++) o->points[i] = pts[i * step];
    o->segments = new Segment[o->segmentCount];
    o->flags |= 8;
    fn_8026E158(o);
    o->f28 = 1e38f;
    o->f2c = 1e38f;
    o->pos.Set(0.0f, 0.0f, 0.0f);
    o->dist = 0.0f;
    o->along = 0.0f;
    o->prev = 0;
    o->cur = 0;
    o->f50 = 0;
    o->t = 0.0f;
    Vec3f mn = o->points[0];
    Vec3f mx = o->points[1];
    for (i = 1; i < o->pointCount; i++) {
        const Vec3f& p = o->points[i];
        Vec3f& lo = mn;
        if (GX(p) < GX(mn)) lo.x = p.x;
        else if (GX(p) > GX(mx)) mx.x = p.x;
        if (GY(p) < GY(mn)) lo.y = p.y;
        else if (GY(p) > GY(mx)) mx.y = p.y;
        if (GZ(p) < GZ(mn)) lo.z = p.z;
        else if (GZ(p) > GZ(mx)) mx.z = p.z;
    }
    if (GX(mn) < lbl_804057BC) lbl_804057BC = GX(mn);
    if (GX(mx) > lbl_804057B8) lbl_804057B8 = GX(mx);
    if (GZ(mn) < lbl_804057C4) lbl_804057C4 = GZ(mn);
    if (GZ(mx) > lbl_804057C0) lbl_804057C0 = GZ(mx);
    if (lbl_804057B8 - lbl_804057BC > lbl_804057C0 - lbl_804057C4) {
        lbl_803D5768[0] = 0.0f;
        lbl_804057CC = lbl_804057BC;
        lbl_804057C8 = lbl_804057B8;
        lbl_803D5768[2] = (lbl_804057B8 + lbl_804057BC) * 0.5f - (lbl_804057C0 + lbl_804057C4) * 0.5f;
    } else {
        lbl_803D5768[2] = 0.0f;
        lbl_804057CC = lbl_804057C4;
        lbl_804057C8 = lbl_804057C0;
        lbl_803D5768[0] = (lbl_804057C0 + lbl_804057C4) * 0.5f - (lbl_804057B8 + lbl_804057BC) * 0.5f;
    }
    return o;
}
