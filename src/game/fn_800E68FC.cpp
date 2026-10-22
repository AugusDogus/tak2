#include "port/types.h"
#include "math/vec.h"
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
extern "C" char lbl_8035D98C[];
extern "C" void fn_801C0BFC(char*, char*, int);
extern "C" void fn_800E68FC(char* p) { Vec3f d = *(Vec3f*)(p + 0x58); PORT_F(Vec3f, p, 0x2abc) = d; if (PORT_F(S32, p, 0x2c00)) { PORT_F(Vec3f, p, 0x2abc) = Neg(PORT_F(Vec3f, p, 0x2abc)); d = PORT_F(Vec3f, p, 0x2abc); } PORT_F(S32, p, 0x2ad4) = 1; fn_801C0BFC(lbl_8035D98C, p + 0x34, 0); }
