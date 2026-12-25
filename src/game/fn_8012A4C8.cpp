#include "port/types.h"
extern "C" char lbl_8036BD78[];
extern "C" char* fn_80119EA8(char*);
extern "C" char* fn_8012A4C8(char* p, int a, int b) { PORT_F(S32, p, 0) = a; PORT_F(GP(char), p, 4) = lbl_8036BD78; fn_80119EA8(p + 8); PORT_F(S32, p, 0xf0) = b; return p; }
