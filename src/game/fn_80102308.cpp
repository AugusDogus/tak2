#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035F254[];
extern "C" F32 lbl_8035F258[];
extern "C" const F32 lbl_80406F68;
extern "C" const F32 lbl_80406F88;
extern "C" float fn_8018C24C(float, float);
static inline float Atan2(float y, float x) { float z = lbl_8035F254[0]; if (x == z) { if (y == z) return z; if (y > z) return lbl_80406F68 * lbl_8035F258[0]; return -lbl_80406F68 * lbl_8035F258[0]; } return fn_8018C24C(y, x); }
extern "C" float fn_80102308(char* p) { if (PORT_F(S32, p, 0x18) == 8) { Vec3f t = *(Vec3f*)(p + 0x20) - *(Vec3f*)(p + 0x2c); Vec3f d = t; return Atan2(d.x, d.z); } return PORT_F(F32, p, 0x60) * lbl_80406F88; }
// ppcdiff-run: PPC_POKE=a1+0x18=8,a1+0x28=0,a1+0x34=0,a1+0x20=0x3f800000,a1+0x2c=0
// ppcdiff-run: PPC_POKE=a1+0x18=8,a1+0x28=0,a1+0x34=0,a1+0x20=0,a1+0x2c=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0x18=8,a1+0x28=0,a1+0x34=0,a1+0x20=0,a1+0x2c=0
// ppcdiff-run: PPC_POKE=a1+0x18=8
// ppcdiff-run: PPC_POKE=a1+0x18=7
