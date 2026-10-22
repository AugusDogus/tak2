#include "port/types.h"
extern "C" int fn_801D5A28(char*);
extern "C" int fn_800BA260(char* p) { int r = fn_801D5A28(p + 0x7ec); PORT_F(S32, p, 0x820) = r; return r != 0; }
