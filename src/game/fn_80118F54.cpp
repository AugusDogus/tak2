#include "port/types.h"
extern "C" void fn_80118F54(char* p, float f) { PORT_F(F32, p, 0x6738) = f; PORT_F(S32, p, 0x6740) = 1; }
