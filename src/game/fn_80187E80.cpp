#include "port/types.h"
extern "C" F32 lbl_80377ED4[];
extern "C" F32 lbl_80377ED8[];
extern "C" void fn_80187E80(char* p, float t) { if (t < lbl_80377ED4[0]) t = lbl_80377ED4[0]; if (t > lbl_80377ED8[0]) t = lbl_80377ED8[0]; float v = t * PORT_F(F32, p, 0x38) + PORT_F(F32, p, 0x34); PORT_F(F32, p, 0x9c) = v; PORT_F(F32, p, 0xa0) = PORT_F(F32, p, 0x3c) * v; }
