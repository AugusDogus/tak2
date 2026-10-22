#include "port/types.h"
#include "math/vec.h"
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
extern "C" F32 lbl_80361A7C[];
extern "C" {
void fn_8022B108(char*, S32*, Vec3f*); // out a2=4 a3=3
}
extern "C" void fn_8013D8B4(char*, S32*);
extern "C" int fn_8013D700(char* p, char* q) { int r; if (PORT_F(S32, q, 0x14) == 3) { S32 b[4]; Vec3f n; fn_8022B108(q, b, &n); char* s = p + 8; if (PORT_F(S32, q, 0x1c) == PORT_F(S32, s, 4)) n = Neg(n); if (n.y > lbl_80361A7C[0]) { fn_8013D8B4(s, b); r = 1; } else r = 0; } else r = 0; PORT_F(S32, p, 4) = r; return r; }
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a2+0x14=3,a2+0x1c=5,0x9250000c=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a2+0x14=3,a2+0x1c=5,0x9250000c=6
// ppcdiff-run: PPC_POKE=a2+0x14=2
