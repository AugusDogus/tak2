#include "port/types.h"
extern "C" F32 lbl_8038B698[];
extern "C" F32 lbl_8038B69C[];
extern "C" float fn_8018CF54(float);
extern "C" void fn_80308860(char* p, float d2) { float r = PORT_F(F32, p, 0x158); if (!(d2 >= r * r)) PORT_F(F32, p, 0x8c) = PORT_F(F32, p, 0x120) * PORT_F(F32, p, 0x124); else { float d = fn_8018CF54(d2); float t = lbl_8038B698[0] - (d - PORT_F(F32, p, 0x158)) * PORT_F(F32, p, 0x15c); if (!(t >= lbl_8038B69C[0])) t = lbl_8038B69C[0]; PORT_F(F32, p, 0x8c) = PORT_F(F32, p, 0x120) * PORT_F(F32, p, 0x124) * t; } }
