#include "port/types.h"
extern "C" F32 lbl_8038B678[]; extern "C" F32 lbl_8038B67C[];
extern "C" void fn_8030850C(float, float, S32*, S32*, F32*);
extern "C" void fn_803085B4(char*, int, int, float);
extern "C" void fn_80308400(char* p, F32* pos, float v) { S32 i0, i1; F32 fx; fn_8030850C(pos[0], PORT_F(F32, p, 0xa4), &i0, &i1, &fx); S32 j0, j1; F32 fz; fn_8030850C(pos[1], PORT_F(F32, p, 0xa8), &j0, &j1, &fz); float one = lbl_8038B678[0]; float ax = one - fx; float az = one - fz; float w = v * lbl_8038B67C[0]; fn_803085B4(p, i0, j0, (ax + az) * w); fn_803085B4(p, i1, j0, (fx + az) * w); fn_803085B4(p, i0, j1, (ax + fz) * w); fn_803085B4(p, i1, j1, (fx + fz) * w); }
