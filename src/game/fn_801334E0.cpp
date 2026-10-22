#include "port/types.h"
extern "C" F32 lbl_80361730[];
extern "C" F32 lbl_80361734[];
extern "C" void fn_801334E0(char* p, F32* o1, F32* o2, F32* o3, float t) { float k = lbl_80361730[0]; float n = -PORT_F(F32, PORT_F(GP(char), p, 0), 0x2d4); *o3 = n; float s = PORT_F(F32, PORT_F(GP(char), p, 0), 0x3a8); if (s < k) *o3 = n - PORT_F(F32, p, 0x2800) * s; *o2 = *o3 * t + PORT_F(F32, PORT_F(GP(char), p, 0), 0x3a8); float u = t * lbl_80361734[0]; *o1 = (*o3 * u + PORT_F(F32, PORT_F(GP(char), p, 0), 0x3a8)) * t; }
