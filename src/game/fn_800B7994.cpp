#include "port/types.h"
extern "C" void fn_800B6A34(char*, int);
extern "C" int fn_800B6218(char*);
extern "C" void fn_800B607C(char*);
extern "C" int fn_800B7994(char* p) { if (PORT_F(S32, p, 0x878) && PORT_F(S32, p, 0x898)) { if (PORT_F(S32, p, 0x824) != 9) PORT_F(S32, p, 0x878) = 0; fn_800B6A34(p, 0); return 0; } if (!fn_800B6218(p)) return 0; fn_800B607C(p); return 1; }
