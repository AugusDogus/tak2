#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035FB30[]; extern "C" F32 lbl_8035FB34[];
extern "C" char lbl_80354DF4[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_802AB650(char*, int);
extern "C" int fn_8023B958(char*, char*, U8*);
extern "C" Vec3f fn_8023BE98(char*, int);
extern "C" void fn_8028D774(char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_801160A0(char* p, int i) { S32 own = 1; char* h = fn_802AB73C(PORT_F(GP(char), p, 0x80), i, &own); int k = fn_802AB650(PORT_F(GP(char), p, 0x80), i); Vec3f v; if (k == 1) { U8 b; fn_8023B958(p, lbl_80354DF4, &b); Vec3f t = fn_8023BE98(p, b); v = t; v.y = PORT_F(F32, p, 0x38); } else v = *(Vec3f*)(p + 0x34); fn_8028D774(h, &v, 0, 0, 0, 0, lbl_8035FB30[0], lbl_8035FB34[0], lbl_8035FB34[0], lbl_8035FB34[0], 0, -1, 0, 0); own = 0; }
// ppcdiff-run: PPC_RET=fn_802AB650=1
// ppcdiff-run: PPC_RET=fn_802AB650=0
// ppcdiff-run: PPC_RET=fn_802AB650=2
