#include "port/types.h"
struct S5 { S32 v[5]; };
extern "C" const F32 lbl_80360490[];
extern "C" F32 lbl_803D5278[];
extern "C" void fn_8011D460(char* p) { float t = PORT_F(F32, p, 0x70); if (t <= lbl_80360490[0]) return; float e = PORT_F(F32, p, 0x58), d = PORT_F(F32, p, 0x54), a = PORT_F(F32, p, 0x48), b = PORT_F(F32, p, 0x4c), c = PORT_F(F32, p, 0x50); PORT_F(F32, p, 0x58) = (PORT_F(F32, p, 0x6c) - e) * t + e; PORT_F(F32, p, 0x54) = (PORT_F(F32, p, 0x68) - d) * t + d; PORT_F(F32, p, 0x48) = (PORT_F(F32, p, 0x5c) - a) * t + a; PORT_F(F32, p, 0x4c) = (PORT_F(F32, p, 0x60) - b) * t + b; PORT_F(F32, p, 0x50) = (PORT_F(F32, p, 0x64) - c) * t + c; float n = t - lbl_803D5278[0]; PORT_F(F32, p, 0x70) = n; if (n > lbl_80360490[0]) return; PORT_F(S5, p, 0x48) = PORT_F(S5, p, 0x5c); }
