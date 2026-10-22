#include "port/types.h"
extern "C" void fn_800AA4F0(char* p) { PORT_F(S32, p, 0x524) = 0; if (PORT_F(U32, p, 0x538) & 0x40) PORT_F(S32, p, 0x52c) = 0; }
