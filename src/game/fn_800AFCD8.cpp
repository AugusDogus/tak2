#include "port/types.h"
extern "C" F32 lbl_8035B6A0[];
extern "C" F32 lbl_8035B6A4[];
extern "C" void fn_800AFCD8(char* p) { PORT_F(F32, p, 0x5c) = lbl_8035B6A0[0]; PORT_F(U32, p, 0xb8) = (PORT_F(U32, p, 0xb8) | 0x80000000) & ~0x60000000; float k = lbl_8035B6A4[0]; PORT_F(F32, p, 0x60) = k; PORT_F(F32, p, 0x70) = k; PORT_F(F32, p, 0x6c) = k; }
