#include "port/types.h"
#include "math/vec.h"
extern "C" S32 lbl_80405F88;
extern "C" S32 lbl_80405BF8;
extern "C" char* fn_8009C264(int, Vec3f*, int);
extern "C" float fn_801CDFCC(S32*, float, float);
extern "C" void fn_8009C0C4(char*, float);
static inline void L(Vec3f& v, float h) { if (!(h >= v.y)) v.y = v.y - (v.y - h) * 0.5f; } extern "C" void fn_800D0928(char* p) { Vec3f v = *(Vec3f*)(p + 0x34); int k; switch (PORT_F(S32, p, 0x824)) { case 0: case 1: case 2: k = 6; break; case 5: k = 0xd; L(v, PORT_F(F32, p, 0x910)); break; default: k = 0xd; break; } char* o = fn_8009C264(k, &v, PORT_F(S32, p, 0x408)); if (o) { PORT_F(F32, o, 0x5d0) = 1.25f; fn_8009C0C4(o, fn_801CDFCC(&lbl_80405F88, 6.0f, 10.0f)); PORT_F(S32, o, 0x1c) = lbl_80405BF8; } }
// ppcdiff-run: PPC_POKE=a1+0x824=0,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=1,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=2,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=5,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=7,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=0xffffffff,a1+0x910=0x3f800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x824=5,a1+0x910=0x40800000,a1+0x38=0x40000000
// ppcdiff-run: PPC_RET=fn_8009C264=0
