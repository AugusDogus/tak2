#include "port/types.h"
extern "C" F32 lbl_80360A64[];
extern "C" char lbl_80360A4C[];
extern "C" void fn_80124098(char*);
extern "C" void fn_80124038(char*);
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_80123F04(char* p, int x) { if (!PORT_F(S32, p, 0x1a8)) fn_80124098(p); else if (!(PORT_F(F32, p, 0x1ac) > lbl_80360A64[0])) fn_80124038(p); else { fn_801150F4(PORT_F(GP(char), p, 0), lbl_80360A4C, 2, x); PORT_F(S32, p, 0x1a4) = 2; } }
