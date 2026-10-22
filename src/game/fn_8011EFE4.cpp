#include "port/types.h"
extern "C" const F32 lbl_80406F70;
extern "C" void fn_8011EFE4(char* p, float a, float b) { float k = lbl_80406F70; char* q = PORT_F(GP(char), p, 0xf0); float v = b * k; float c = PORT_F(F32, p, 0x128); PORT_F(S32, q, 0x6b8) = 1; if (v < -k) PORT_F(F32, q, 0x6bc) = -k; else if (v > k) PORT_F(F32, q, 0x6bc) = k; else PORT_F(F32, q, 0x6bc) = v; PORT_F(F32, q, 0x6c0) = c; q = PORT_F(GP(char), p, 0xf0); PORT_F(F32, q, 0x6b4) = PORT_F(F32, p, 0x13c); PORT_F(S32, q, 0x6ac) = 0; PORT_F(F32, q, 0x6b0) = -a * PORT_F(F32, p, 0x12c); }
