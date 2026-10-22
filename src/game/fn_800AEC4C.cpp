#include "port/types.h"
extern "C" void fn_8023E7CC(char*);
extern "C" void fn_800AEC4C(char* p) { char* q = PORT_F(GP(char), p, 0x7c); if (q) delete[] q; PORT_F(S32, p, 0x7c) = 0; fn_8023E7CC(p); }
