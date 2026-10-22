#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" F32 lbl_8036174C[];
extern "C" void fn_8013368C(char* p, F32* a, V3* b, V3* out) { PORT_F(V3, PORT_F(GP(char), p, 0), 0x64) = *b; F32* o = (F32*)(p + 0x2868); F32 t[3]; t[2] = a[2] - o[2]; t[1] = a[1] - o[1]; t[0] = a[0] - o[0]; *out = *(V3*)t; float k = lbl_8036174C[0]; F32* w = (F32*)(p + 0x28b0); w[0] = k; w[2] = k; w[1] = k; }
