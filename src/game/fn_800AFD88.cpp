#include "port/types.h"
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#include "math/vec.h"
extern "C" S32 lbl_80405B98;
extern "C" Vec3f lbl_803BF758;
extern "C" F32 lbl_8035B6B8[];
extern "C" float fn_8018D25C(float);
extern "C" float fn_8018D424(float);
extern "C" Vec3f* fn_800AFD88(char* p) { if (!lbl_80405B98) lbl_80405B98 = 1; Vec3f* v = (Vec3f*)(p + 0x6c); float x = v->x * fn_8018D25C(PORT_F(F32, p, 0xac)); float y = v->y; float z = PORT_F(F32, p, 0x6c) * -fn_8018D424(PORT_F(F32, p, 0xac)); Vec3f t = Vec3f(x, y, z) * lbl_8035B6B8[0]; lbl_803BF758.Set(x, y, z); Vec3f u = t; lbl_803BF758 = u; return &lbl_803BF758; }
