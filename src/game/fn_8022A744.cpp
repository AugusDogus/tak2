#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { extern F32 lbl_8037F7F8[], lbl_8037F7FC[], lbl_8037F800[], lbl_8037F804[]; }   // -FLT_MAX, FLT_MAX, 1.0f, 0.0f

// One slab of the segment/box test: the segment moves e per unit parameter from the offset off (relative to the box
// centre); the slab is +-h wide. Narrows the parameter interval [tmin, tmax], remembering which face (i0 / i1) set each end.
static inline bool Slab(float e, float off, float h, int i0, int i1, float& tmin, float& tmax, int& fmin, int& fmax) {
    if (IsZero(e, fabsf(off) + h)) return !(fabsf(off) > h);
    float ta = (off + h) / e;
    float tb = (off - h) / e;
    if (!(tb > ta)) {
        if (tb > tmax) return false;
        if (ta < tmin) return false;
        if (tb > tmin) { fmin = i0; tmin = tb; }
        if (ta < tmax) { fmax = i1; tmax = ta; }
    } else {
        if (ta > tmax) return false;
        if (tb < tmin) return false;
        if (ta > tmin) { fmin = i1; tmin = ta; }
        if (tb < tmax) { fmax = i0; tmax = tb; }
    }
    return true;
}

// Segment (from the origin along e = 2*A, offset d = B - A) against an oriented box c (half extents c+0x10/0x14/0x18,
// matrix *(c+0x20), centre *(c+0x24)): records the entry hit (parameter >= 0) and the exit hit (parameter < 1) in the
// collector r (count r+0xb4, face|tag words r+0xb8, world positions r+0x178).
extern "C" void fn_8022A744(char* r, Vec3f* B, Vec3f* A, char* c, int tag) {
    Vec3f d = *B - *A;
    Vec3f e = Vec3f(A->x + A->x, A->y + A->y, A->z + A->z);
    float tmin = lbl_8037F7F8[0];
    float tmax = lbl_8037F7FC[0];
    int fmin;
    int fmax;
    bool ok = Slab(e.x, -d.x, F(float, c, 0x10), 0, 1, tmin, tmax, fmin, fmax) &&
              Slab(e.y, -d.y, F(float, c, 0x14), 2, 3, tmin, tmax, fmin, fmax) &&
              Slab(e.z, -d.z, F(float, c, 0x18), 4, 5, tmin, tmax, fmin, fmax);
    if (!ok) return;
    if (tmin > lbl_8037F800[0]) return;
    if (!(tmax > lbl_8037F804[0])) return;
    if (!(tmin < lbl_8037F804[0])) {
        Vec3f s = e * tmin;
        F(int, r, 0xb8 + F(int, r, 0xb4) * 4) = fmin | tag;
        Vec3f p = d + s;
        F32* m = F(F32*, c, 0x20);
        F32* t = F(F32*, c, 0x24);
        Vec3f w = Vec3f(p.x * m[0] + p.y * m[3] + p.z * m[6], p.x * m[1] + p.y * m[4] + p.z * m[7],
                        p.x * m[2] + p.y * m[5] + p.z * m[8]);
        w = Vec3f(w.x + t[0], w.y + t[1], w.z + t[2]);
        F(Vec3f, r, 0x178 + F(int, r, 0xb4) * 12) = w;
        F(int, r, 0xb4) = F(int, r, 0xb4) + 1;
    }
    if (!(tmax >= lbl_8037F800[0])) {
        Vec3f s = e * tmax;
        F(int, r, 0xb8 + F(int, r, 0xb4) * 4) = fmax | tag;
        Vec3f p = d + s;
        F32* m = F(F32*, c, 0x20);
        F32* t = F(F32*, c, 0x24);
        Vec3f w = Vec3f(p.x * m[0] + p.y * m[3] + p.z * m[6], p.x * m[1] + p.y * m[4] + p.z * m[7],
                        p.x * m[2] + p.y * m[5] + p.z * m[8]);
        w = Vec3f(w.x + t[0], w.y + t[1], w.z + t[2]);
        F(Vec3f, r, 0x178 + F(int, r, 0xb4) * 12) = w;
        F(int, r, 0xb4) = F(int, r, 0xb4) + 1;
    }
}
