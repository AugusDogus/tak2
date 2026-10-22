#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x460=0x40a00000,a1+0x464=0x40e00000,a1+0x484=0xbf800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x460=0x3f800000,a1+0x464=0x41000000,a1+0x484=0xc0000000
#include "math/vec.h"
struct B { S32 a; Vec3f mn; Vec3f mx; F32 r; };
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
extern "C" void fn_800AE22C(char* p) { float m = __builtin_fabsf(PORT_F(F32, p, 0x484)); if (PORT_F(F32, p, 0x460) > m) m = PORT_F(F32, p, 0x460); B* b = (B*)(p + 0x138); b->mx.x = m; b->mx.y = m; b->mn = Neg(b->mx); b->r = b->mx.Length(); }
