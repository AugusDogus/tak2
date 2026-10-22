#include "port/types.h"
#include "math/vec.h"
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { return Vec3f(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y); }
extern "C" Vec3f fn_80114DD0(char* p, Vec3f* q) { Vec3f d = *(Vec3f*)(p + 0x34) - *q; Vec3f w = *(Vec3f*)(p + 0x70) * *(Mtx33*)(p + 0x40); Vec3f c = Cross(d, w); Vec3f t = c; return *(Vec3f*)(p + 0x64) + t; }
