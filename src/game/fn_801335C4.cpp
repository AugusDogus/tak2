#include "port/types.h"
extern "C" F32 lbl_80361740[];
extern "C" F32 lbl_80361744[];
extern "C" void fn_801335C4(char* p, F32* a, F32* b, F32* out, float t) { char* q = PORT_F(GP(char), p, 0); F32* v = (F32*)(q + 0x64); v[0] = b[0]; v[2] = b[2]; v[1] = -PORT_F(F32, q, 0x2d4) * t + PORT_F(F32, q, 0x3a8); float u = t * lbl_80361740[0]; q = PORT_F(GP(char), p, 0); out[1] = (PORT_F(F32, q, 0x2d4) * u + PORT_F(F32, q, 0x3a8)) * t; out[0] = a[0] - PORT_F(F32, p, 0x2868); out[2] = a[2] - PORT_F(F32, p, 0x2870); float k = lbl_80361744[0]; F32* w = (F32*)(p + 0x28b0); w[0] = k; w[2] = k; w[1] = k; }
