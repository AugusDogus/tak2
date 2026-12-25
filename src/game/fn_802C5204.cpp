// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct { F32 x; F32 y; F32 z; } Vec3f;
typedef struct { F32 minX; F32 minZ; char pad[12]; F32 invCell; S32 nx; S32 nz; } Grid;
}
extern "C" int SpatialGrid__GetCell(Grid *grid, Vec3f *pt, S32 *outX, S32 *outZ) {
    float ax = pt->x;
    float minX = grid->minX;
    float s1 = grid->invCell;
    float dx = ax - minX;
    float az = pt->z;
    float fx = dx * s1;
    float minZ = grid->minZ;
    float dz = az - minZ;
    int ix = (int)fx;
    int iz;
    float fz;
    *outX = ix;
    if (ix < 0 || ix >= grid->nx) return 0;
    fz = dz * grid->invCell;
    iz = (int)fz;
    *outZ = iz;
    if (iz < 0 || iz >= grid->nz) return 0;
    return 1;
}
