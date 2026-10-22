#include "port/types.h"
extern "C" int fn_80054618(char*, int, int);
extern "C" int fn_80119C88(char* p) { if (PORT_F(S32, p, 8)) return fn_80054618(PORT_F(GP(char), p, 4), 7, 1); return 0; }
