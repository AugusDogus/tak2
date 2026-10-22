#include "port/types.h"
struct R { S32 w[6]; };
extern "C" void fn_80186084(char* p, R* r) { PORT_F(S32, p, 0) = 1; PORT_F(R, p, 0x14) = *r; }
