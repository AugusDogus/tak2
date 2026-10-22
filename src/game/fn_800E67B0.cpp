#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035D988[];
extern "C" void fn_800E67B0(char* p, Vec3f* out) { float k = lbl_8035D988[0]; Vec3f o(k, k, k); Vec3f* s = (Vec3f*)(p + 0x544); Vec3f u(s->x + o.x, s->y, s->z); Vec3f r = u * *(Mtx33*)(p + 0x40); *out = r + *(Vec3f*)(p + 0x34); }
