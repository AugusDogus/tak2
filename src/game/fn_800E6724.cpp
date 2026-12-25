#include "port/types.h"
#include "math/vec.h"
struct Ob { char p0[0x40]; Mtx33 rot; char p64[0x424 - 0x64]; S32 lo; S32 hi; char p42c[0x44]; F32 limit; };
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v) {
  return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2], v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5], v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Y(const Vec3f& v) { return v.y; }
extern "C" int fn_800E6724(Ob* p, int x, Vec3f* v) {
  if (Y(MulCol(p->rot, *v)) > p->limit) return p->hi;
  return p->lo;
}
