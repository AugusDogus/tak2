#include "port/types.h"
extern "C" int fn_80150A28(char* p) { if (PORT_F(GP(char), p, 0xb0) == p + 0xb8) return 0; return 1; }
