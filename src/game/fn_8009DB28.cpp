#include "port/types.h"
#include "math/vec.h"
extern "C" void AABB__IncludeTransformedPoint(Mtx33* M, F32* mn, F32* mx, float x, float y, float z) { Vec3f v(x, y, z); Vec3f* pv = &v; v = v * *M; if (!(pv->x >= mn[0])) mn[0] = pv->x; if (!(pv->x <= mx[0])) mx[0] = pv->x; if (!(pv->y >= mn[1])) mn[1] = pv->y; if (!(pv->y <= mx[1])) mx[1] = pv->y; if (!(pv->z >= mn[2])) mn[2] = pv->z; if (!(pv->z <= mx[2])) mx[2] = pv->z; }
