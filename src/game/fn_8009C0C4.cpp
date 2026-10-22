#include "port/types.h"
extern "C" const F32 lbl_8035A214[];
extern "C" const F32 lbl_8035A218[];
extern "C" const F32 lbl_8035A21C[];
extern "C" S32 lbl_80405F88;
extern "C" float fn_801CDFCC(S32*, float, float);
extern "C" void fn_8009C0C4(char* p, float v) { float c = PORT_F(F32, p, 0x634); if (c != lbl_8035A214[0] && v > c) return; PORT_F(F32, p, 0x634) = v; float r = fn_801CDFCC(&lbl_80405F88, lbl_8035A218[0], lbl_8035A21C[0]); PORT_F(F32, p, 0x638) = PORT_F(F32, p, 0x634) * r; }
