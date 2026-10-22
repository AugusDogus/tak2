#include "port/types.h"
extern "C" void fn_80287308(char*);
extern "C" void fn_8012BF38(char* p) { char* q = PORT_F(GP(char), p, 0x2e0); if (q) { fn_80287308(q); PORT_F(GP(char), p, 0x2e0) = 0; } }
