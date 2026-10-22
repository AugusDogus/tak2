#include "port/types.h"
#include "math/vec.h"
static inline float Dot(const Vec3f& x, const Vec3f& y) { return (x * y).Ref().Sum(); }
extern "C" void fn_80300EA8(char* p, int i, int j, Vec3f* a, Vec3f* b) { Vec3f e = *a * (2.0f * Dot(*a, *b)) - *b; char* o = PORT_F(GP(char), p + i * 4, 0x1f0); F32* dst = (F32*)(PORT_F(GP(char), o, 0x2c) + (j * PORT_F(S32, o, 0x24) + PORT_F(S32, o, 0x44))); dst[0] = e.x; dst[1] = e.z; }
