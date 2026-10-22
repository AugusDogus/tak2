#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a4=2
// ppcdiff-run: PPC_ARGS=a5=2
#include "math/vec.h"
extern "C" {
extern const F32 lbl_803809FC[];
}
extern "C" int fn_8024DE20(int a1, int a2, Vec3f* B, Vec3f* d, Vec3f* A, F32* out, Vec3f* ov)
{
    float K = lbl_803809FC[0];
    float dx = d->x, dy = d->y, dz = d->z;
    Vec3f ad(__builtin_fabs(dx), __builtin_fabs(dy), __builtin_fabs(dz));
    float v[6];
    v[0] = (A->x + ad.x) - __builtin_fabs(B->x);
    if (v[0] < K)
        return 0;
    v[1] = (A->y + ad.y) - __builtin_fabs(B->y);
    if (v[1] < K)
        return 0;
    v[2] = (A->z + ad.z) - __builtin_fabs(B->z);
    if (v[2] < K)
        return 0;
    float c1 = B->z * dy - B->y * dz;
    v[3] = (A->y * ad.z + A->z * ad.y) - __builtin_fabs(c1);
    if (v[3] < K)
        return 0;
    float c2 = B->x * dz - B->z * dx;
    v[4] = (A->x * ad.z + A->z * ad.x) - __builtin_fabs(c2);
    if (v[4] < K)
        return 0;
    float c3 = B->y * dx - B->x * dy;
    v[5] = (A->x * ad.y + A->y * ad.x) - __builtin_fabs(c3);
    if (v[5] < K)
        return 0;
    int idx;
    if (v[0] < v[1])
        idx = (v[0] >= v[2]) ? 2 : 0;
    else
        idx = (v[1] >= v[2]) ? 2 : 1;
    *out = v[idx] * v[idx];
    float q1 = v[3] / (dy * dy + dz * dz);
    if (v[3] * q1 < *out) {
        *out = v[3] * q1;
        idx = 3;
    }
    float q2 = v[4] / (dz * dz + dx * dx);
    if (v[4] * q2 < *out) {
        *out = v[4] * q2;
        idx = 4;
    }
    float q3 = v[5] / (dy * dy + dx * dx);
    if (v[5] * q3 < *out) {
        *out = v[5] * q3;
        idx = 5;
    }
    switch (idx) {
    case 0:
        return (B->x >= K) ? 1 : 2;
    case 1:
        return (B->y >= K) ? 3 : 4;
    case 2:
        return (B->z >= K) ? 5 : 6;
    case 3:
        ov->x = K;
        if (c1 < K) {
            ov->y = q1 * dz;
            ov->z = -q1 * dy;
        } else {
            ov->y = -q1 * dz;
            ov->z = q1 * dy;
        }
        break;
    case 4:
        ov->y = K;
        if (c2 < K) {
            ov->x = -q2 * dz;
            ov->z = q2 * dz;
        } else {
            ov->x = q2 * dz;
            ov->z = -q2 * dz;
        }
        break;
    default:
        ov->z = K;
        if (c3 < K) {
            ov->x = q3 * dy;
            ov->y = -q3 * dx;
        } else {
            ov->x = -q3 * dy;
            ov->y = q3 * dx;
        }
        break;
    }
    return 7;
}
