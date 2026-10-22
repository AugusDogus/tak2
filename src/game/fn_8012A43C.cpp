#include "port/types.h"
static inline void Set(char* p, char* v) { PORT_F(GP(char), p, 0xc) = v; PORT_F(GP(char), p, 8) = v; }
extern "C" void fn_8012A43C(char* p, int k) { switch (k) { case 0: Set(p, p + 0x10); break; case 1: Set(p, p + 0x1b4); break; } }
