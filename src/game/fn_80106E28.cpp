#include "port/types.h"
extern "C" const F32 lbl_8035F3B4[];
extern "C" const F32 lbl_8035F3B8[];
extern "C" void fn_80106E28(char* x, char* r, float a, float b) { PORT_F(F32, r, 0xc) = a; if (__builtin_fabsf(b) < lbl_8035F3B4[0]) { PORT_F(F32, r, 8) = a; PORT_F(F32, r, 0x10) = lbl_8035F3B8[0]; } else PORT_F(F32, r, 0x10) = (a - PORT_F(F32, r, 8)) / b; }
