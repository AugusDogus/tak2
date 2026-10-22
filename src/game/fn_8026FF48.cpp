#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_8026F9E0(void* sink);                 // reset the bounds accumulator
void fn_8026FA30(void* sink, Vec3f* p);       // add a point to the accumulator   in a2=3
}

// Point times a 4x4 matrix (rows 0-2) plus the translation row.
static inline Vec3f Xf(const Vec3f& v, const F32* M) {
    return Vec3f(v.x * M[0] + v.y * M[4] + v.z * M[8] + M[12],
                 v.x * M[1] + v.y * M[5] + v.z * M[9] + M[13],
                 v.x * M[2] + v.y * M[6] + v.z * M[10] + M[14]);
}

// Transform the corners of the box (min at box[0..2], max at box[3..5]) by M and add them to the bounds
// accumulator. The original adds (min,min,min), (min,min,max) twice, (min,max,max), (max,min,min),
// (max,min,max) twice and (max,max,max): two corners are missing and two repeated (a copy/paste slip).
extern "C" void fn_8026FF48(F32* box, char* sink, F32* M) {
    fn_8026F9E0(sink);
    F32* hi = box + 3;
    Vec3f v = *(Vec3f*)box;
    Vec3f* pv = &v;
    Vec3f p;
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->z = hi[2];
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->y = box[1]; pv->z = hi[2];
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->y = hi[1];
    p = Xf(v, M); fn_8026FA30(sink, &p);
    v.x = box[3]; pv->y = box[1]; pv->z = box[2];
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->z = hi[2];
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->y = box[1]; pv->z = hi[2];
    p = Xf(v, M); fn_8026FA30(sink, &p);
    pv->y = hi[1];
    p = Xf(v, M); fn_8026FA30(sink, &p);
}
