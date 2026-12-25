#include "port/types.h"
#include "math/vec.h"
struct Box { Vec3f lo, hi; };
// Small pointer class: one word, set by its constructor.
struct Vec3Ptr {
    Vec3f* p;
    Vec3Ptr(Vec3f* q) : p(q) {}
    Vec3f* operator->() const { return p; }
};
extern "C" {
void AABB__SetEmpty(void* sink);                 // reset the bounds accumulator
void fn_8026FA30(void* sink, Vec3f* p);       // add a point to the accumulator
}

// Point times a 4x4 matrix (rows 0-2) plus the translation row.
static inline Vec3f Xf(const Vec3f& v, const F32* M) {
    return Vec3f(v.x * M[0] + v.y * M[4] + v.z * M[8] + M[12],
                 v.x * M[1] + v.y * M[5] + v.z * M[9] + M[13],
                 v.x * M[2] + v.y * M[6] + v.z * M[10] + M[14]);
}

// Transform the corners of the box by M and add them to the bounds accumulator. The original adds
// (min,min,min), (min,min,max) twice, (min,max,max), (max,min,min), (max,min,max) twice and
// (max,max,max): two corners are missing and two repeated (a copy/paste slip).
extern "C" void fn_8026FF48(Box* box, void* sink, F32* M) {
    AABB__SetEmpty(sink);
    Vec3Ptr hi(&box->hi);
    Vec3f v = box->lo;
    Vec3f* pv = &v;
    Vec3f p;
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->z = hi->z;
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->y = box->lo.y; pv->z = hi->z;
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->y = hi->y;
    p = Xf(v, M); fn_8026FA30(sink, &p);
    v.Set(hi->x, box->lo.y, box->lo.z);
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->z = hi->z;
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->y = box->lo.y; pv->z = hi->z;
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->y = hi->y;
    p = Xf(v, M); fn_8026FA30(sink, &p);
}
