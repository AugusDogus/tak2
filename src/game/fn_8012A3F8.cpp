#include "port/types.h"
extern "C" int fn_8012A3F8(char* p) { char* q = PORT_F(GP(char), p, 8); if (q == p + 0x10) return 0; if (q == p + 0x1b4) return 1; if (q == p + 0x3e0) return 2; return 0; }
