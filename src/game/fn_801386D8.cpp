#include "port/types.h"
extern "C" int ts_GetCurrentScript(char*, int);
extern "C" int fn_801386D8(char* p) { short s = ts_GetCurrentScript(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if ((unsigned)(s - 0x3e04) <= 2 || s == 0x5602 || s == 0x5603 || s == 0x5600 || s == 0x5601 || s == 0x3f01 || s == 0x3f00 || s == 0x4401 || s == 0x4100 || s == 0x3e01 || s == 0x3e02) return 1; return 0; }
