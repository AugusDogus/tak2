#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035D2E0[]; extern "C" F32 lbl_8035D2E4[]; extern "C" F32 lbl_8035D2E8[]; extern "C" F32 lbl_8035D2EC[];
extern "C" float fn_800D3B44(char*, float);
extern "C" void fn_801C0D58(char*, float);
extern "C" int fn_800D6D68(char* p, float t) { float z = lbl_8035D2E0[0]; Vec3f v(z, z, z); float r = fn_800D3B44(p, t); if (!(r <= t)) { fn_801C0D58(PORT_F(GP(char), p, 0x8e8), lbl_8035D2E4[0]); fn_801C0D58(PORT_F(GP(char), p, 0x8ec), lbl_8035D2E4[0]); PORT_F(Vec3f, p, 0x64) = v; PORT_F(F32, p, 0x534) = lbl_8035D2EC[0]; return 1; } float s = lbl_8035D2E4[0] - (t - r) / t; fn_801C0D58(PORT_F(GP(char), p, 0x8e8), s); fn_801C0D58(PORT_F(GP(char), p, 0x8ec), s); PORT_F(F32, p, 0x534) = z; v.y = lbl_8035D2E8[0]; PORT_F(Vec3f, p, 0x64) = v; return 0; }
