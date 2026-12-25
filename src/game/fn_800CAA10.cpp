#include "port/types.h"
extern "C" F32 lbl_803D525C[];
extern "C" void fn_802057D4(char*, float, float, float);
extern "C" void fn_80205F14(char*, float, float, float);
extern "C" void fn_800CAA10(char* p, float a, float b) { a = __builtin_fabsf(a); b = __builtin_fabsf(b); float x = lbl_803D525C[7] * PORT_F(F32, p, 0x8fc) + PORT_F(F32, p, 0x8f4); PORT_F(F32, p, 0x8f4) = x; PORT_F(F32, p, 0x8f8) = lbl_803D525C[7] * PORT_F(F32, p, 0x900) + PORT_F(F32, p, 0x8f8); if (x > a || !(x >= -a)) PORT_F(F32, p, 0x8fc) = -PORT_F(F32, p, 0x8fc); if (PORT_F(F32, p, 0x8f8) > b || !(PORT_F(F32, p, 0x8f8) >= -b)) PORT_F(F32, p, 0x900) = -PORT_F(F32, p, 0x900); fn_802057D4(p, PORT_F(F32, p, 0x8f4), 0.0f, 0.0f); fn_80205F14(p, PORT_F(F32, p, 0x8f8), 0.0f, 0.0f); }
