#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035D6CC[];
extern "C" void fn_800E06FC(char*);
extern "C" void fn_800E0738(char*);
static inline Vec3f MulT(const Vec3f& v, const F32* m) { return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2], v.x * m[3] + v.y * m[4] + v.z * m[5], v.x * m[6] + v.y * m[7] + v.z * m[8]); }
extern "C" void fn_800E0774(char* p, char* o, float r2) { float q = PORT_F(F32, PORT_F(GP(char), p, 0x9a8), 0x30); if (r2 >= q * q) return; Vec3f a = *(Vec3f*)(o + 0x34); char* t2 = p + 0x34; Vec3f d = a - *(Vec3f*)(t2); F32* t1 = (F32*)(p + 0x40); Vec3f l = MulT(d, t1); if (!(l.x >= lbl_8035D6CC[0])) fn_800E0738(p); else fn_800E06FC(p); }
