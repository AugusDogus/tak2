#include "port/types.h"
extern "C" const F32 lbl_80377EDC[];
extern "C" void fn_80187F20(char* p, int a, float x, float y, float z) { PORT_F(S32, p, 0x30) = a; PORT_F(F32, p, 0x24) = x; PORT_F(F32, p, 0x28) = z; PORT_F(F32, p, 0x2c) = lbl_80377EDC[0] / y; }
