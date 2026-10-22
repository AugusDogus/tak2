#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" F32 lbl_80345330[];
extern "C" void fn_800055EC(char* p, float a, float b) { const F32* k = lbl_80345330; F(F32, p, 0x30) = b; if (a != *k) F(F32, p, 0x38) = a; }
