#include "port/types.h"
extern "C" char* fn_80154C30(char* p, int a, int b) { PORT_F(S32, p, 4) = b; PORT_F(S32, p, 8) = a; PORT_F(S32, p, 0) = 0; return p; }
