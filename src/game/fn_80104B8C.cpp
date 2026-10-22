#include "port/types.h"
extern "C" const F32 lbl_8035F32C[];
extern "C" void fn_80104B8C(char* p, float a, float b) { PORT_F(F32, p, 0x38) = b; if (a != lbl_8035F32C[0]) PORT_F(F32, p, 0x64) = a; }
