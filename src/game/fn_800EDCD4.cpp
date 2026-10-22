#include "port/types.h"
extern "C" int fn_800EDCD4(char* p, int i, int j) { if (i < 0 || i >= PORT_F(S32, p, 0x1c) || j < 0 || j >= PORT_F(S32, p, 0x20)) return -1; return i * PORT_F(S32, p, 0x20) + j; }
