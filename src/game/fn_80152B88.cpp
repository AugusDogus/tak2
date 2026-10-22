#include "port/types.h"
extern "C" int fn_80152B88(char* p) { char* q = PORT_F(GP(char), p, 8); if (q == p + 0x354) return 1; if (q == p + 0x1bc) return 2; if (q == p + 0x10) return 0; if (q == p + 0x4c4) return 3; return 0; }
