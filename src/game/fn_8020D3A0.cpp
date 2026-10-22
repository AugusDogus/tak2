#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff-run: PPC_ARGS=a3=2
// ppcdiff-run: PPC_ARGS=a5=0
// ppcdiff-run: PPC_ARGS=a5=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern F32 lbl_8037ED04[], lbl_8037ED08[]; }   // 1.0f, 0.0f
#define VEC_ONE lbl_8037ED04[0]
#include "math/vec.h"

static inline void Put(F32* r, float x, float y, float z) { r[0] = x; r[1] = y; r[2] = z; }

// Orthonormal frame from the unit vector A: row a of m = A, row b = (v x A), the third row = +-v, where v is a unit vector
// perpendicular to A (built from the axis c, or from A's smallest component when that degenerates). Returns 0 and the
// identity when a/b are not two different axis numbers.
extern "C" int fn_8020D3A0(F32* m, F32* A, unsigned a, int b, int c) {
    if (a > 2 || b < 0 || b > 2 || (int)a == b) {
        float one = lbl_8037ED04[0];
        float zero = lbl_8037ED08[0];
        m[0] = one; m[8] = one; m[7] = zero; m[1] = zero; m[2] = zero; m[3] = zero; m[4] = one; m[5] = zero; m[6] = zero;
        return 0;
    }
    Vec3f v;
    int ok = 0;
    if (c == 0) {
        v.x = lbl_8037ED08[0]; v.y = A[2]; v.z = -A[1];
        float l = v.Length();
        if (!IsZero(l, VEC_ONE)) { v *= VEC_ONE / l; ok = 1; }
    } else if (c == 1) {
        v.x = -A[2]; v.y = lbl_8037ED08[0]; v.z = A[0];
        float l = v.Length();
        if (!IsZero(l, VEC_ONE)) { v *= VEC_ONE / l; ok = 1; }
    } else if (c == 2) {
        v.x = A[1]; v.y = -A[0]; v.z = lbl_8037ED08[0];
        float l = v.Length();
        if (!IsZero(l, VEC_ONE)) { v *= VEC_ONE / l; ok = 1; }
    }
    if (!ok) {
        float ax = fabsf(A[0]), ay = fabsf(A[1]), az = fabsf(A[2]);
        int r;
        if (!(ax >= ay)) r = (ax >= az) ? 2 : 0;
        else r = (ay >= az) ? 2 : 1;
        if (r == 0) { v.x = lbl_8037ED08[0]; v.y = A[2]; v.z = -A[1]; }
        else if (r == 1) { v.x = -A[2]; v.y = lbl_8037ED08[0]; v.z = A[0]; }
        else { v.x = A[1]; v.y = -A[0]; v.z = lbl_8037ED08[0]; }
        float l = v.Length();
        v *= VEC_ONE / l;
    }
    Put(m + 3 * a, A[0], A[1], A[2]);
    Vec3f w = Vec3f(v.y * A[2] - A[1] * v.z, v.z * A[0] - v.x * A[2], v.x * A[1] - v.y * A[0]);
    Put(m + 3 * b, w.x, w.y, w.z);
    if (a == 0) {
        if (b == 1) Put(m + 6, v.x, v.y, v.z);
        else Put(m + 3, -v.x, -v.y, -v.z);
    } else if (a == 1) {
        if (b == 0) Put(m + 6, -v.x, -v.y, -v.z);
        else Put(m, v.x, v.y, v.z);
    } else {
        if (b == 0) Put(m + 3, v.x, v.y, v.z);
        else Put(m, -v.x, -v.y, -v.z);
    }
    return 1;
}
