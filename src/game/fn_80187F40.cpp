#include "port/types.h"
extern "C" F32 lbl_80377EE0[];
extern "C" F32 lbl_80377EE4[];
extern "C" void fn_80187F40(char* p, int keep, float a, float b, float c) { float t; if (keep) t = (PORT_F(F32, p, 0x9c) - PORT_F(F32, p, 0x34)) / PORT_F(F32, p, 0x38); c = c / b; PORT_F(F32, p, 0x34) = a; b = b - a; PORT_F(F32, p, 0x3c) = c; PORT_F(F32, p, 0x38) = b; if (!keep) return; if (t < lbl_80377EE0[0]) t = lbl_80377EE0[0]; if (t > lbl_80377EE4[0]) t = lbl_80377EE4[0]; t = t * b + a; PORT_F(F32, p, 0x9c) = t; PORT_F(F32, p, 0xa0) = c * t; }
