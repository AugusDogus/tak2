#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035EDF4[];
extern "C" F32 lbl_8035EDF8[];
extern "C" F32 lbl_8035EDFC[];
extern "C" const F32 lbl_80406F88;
extern "C" const F32 lbl_80406F68;
extern "C" const F32 lbl_80406F6C;
extern "C" const F32 lbl_80406F8C;
extern "C" {
void fn_800F647C(char*, F32*, float, float); // out a2=4
}
extern "C" void fn_800FC4F8(char* p) { Vec3f v = *(Vec3f*)(PORT_F(GP(char), p, 0x10) + 0x34); F32 o[4]; fn_800F647C(p + 0x30, o, v.x, v.z); float d = o[0] * lbl_80406F88; if (d > lbl_8035EDF4[0] || !(d >= lbl_8035EDF8[0])) d = lbl_8035EDFC[0]; while (d < -lbl_80406F68) d += lbl_80406F6C; while (d > lbl_80406F68) d -= lbl_80406F6C; PORT_F(F32, p + 0x24, 4) = d * lbl_80406F8C; }
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0x3f800000
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0x43b40000
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0xc3b40000
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0x447a0001
// ppcdiff-run: PPC_AFTER=fn_800F647C:a2+0=0x42c80000
