#include "port/types.h"
extern "C" const F32 lbl_80406F88;
extern "C" const F32 lbl_80406F70;
extern "C" F32 lbl_803D5278[];
extern "C" void fn_80157B38(char* p, float a, float b) { float c = lbl_80406F88; float v = PORT_F(F32, p, 0x164) * c + b * (PORT_F(F32, p, 0x134) * c) + PORT_F(F32, p, 0x190) * lbl_803D5278[0] * PORT_F(F32, p, 0x180); float k = lbl_80406F70; char* q = PORT_F(GP(char), p, 0xf0); float e = PORT_F(F32, p, 0x13c); PORT_F(S32, q, 0x6b8) = 1; if (v < -k) PORT_F(F32, q, 0x6bc) = -k; else if (v > k) PORT_F(F32, q, 0x6bc) = k; else PORT_F(F32, q, 0x6bc) = v; PORT_F(F32, q, 0x6c0) = e; q = PORT_F(GP(char), p, 0xf0); PORT_F(F32, q, 0x6b4) = PORT_F(F32, p, 0x154); PORT_F(S32, q, 0x6ac) = 0; PORT_F(F32, q, 0x6b0) = -a * PORT_F(F32, p, 0x140); }
