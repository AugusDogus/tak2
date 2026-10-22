#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_80361A80[];
struct B { S32 a; Vec3f mn; Vec3f mx; F32 r; };
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
extern "C" void fn_8013D7F8(char* p, int a) { PORT_F(S32, p, 4) = a; B* b = (B*)(p + 8); float k = lbl_80361A80[0]; b->mx.Set(k, k, k); b->mn = Neg(b->mx); b->r = b->mx.Length(); }
