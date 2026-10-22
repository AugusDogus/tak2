#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_8035CF00[];
extern "C" const F32 lbl_8035CF04[];
extern "C" const F32 lbl_8035CF08[];
extern "C" const F32 lbl_8035CF0C[];
extern "C" S32 lbl_80405F88;
extern "C" S32 lbl_80405BF8;
extern "C" char* fn_8009C264(int, Vec3f*, int);
extern "C" float fn_801CDFCC(S32*, float, float);
extern "C" void fn_8009C0C4(char*, float);
extern "C" void fn_800D0928(char* p) { Vec3f v = *(Vec3f*)(p + 0x34); int k; switch (PORT_F(S32, p, 0x824)) { case 0: case 1: case 2: k = 6; break; case 5: k = 0xd; if (!(PORT_F(F32, p, 0x910) >= v.y)) v.y = v.y - (v.y - PORT_F(F32, p, 0x910)) * lbl_8035CF00[0]; break; default: k = 0xd; break; } char* o = fn_8009C264(k, &v, PORT_F(S32, p, 0x408)); if (o) { PORT_F(F32, o, 0x5d0) = lbl_8035CF04[0]; fn_8009C0C4(o, fn_801CDFCC(&lbl_80405F88, lbl_8035CF08[0], lbl_8035CF0C[0])); PORT_F(S32, o, 0x1c) = lbl_80405BF8; } }
// ppcdiff-run: PPC_POKE=a1+0x824=0,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=1,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=2,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=5,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=7,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=0xffffffff,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=5,a1+0x910=0x40800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_RET=fn_8009C264=0
