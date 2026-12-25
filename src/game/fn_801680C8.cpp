#include "port/types.h"
extern "C" char lbl_8036B2B0[];
extern "C" char* fn_80119EA8(char*);
extern "C" char* fn_801680C8(char* p, int a, int b) { PORT_F(S32, p, 0) = a; PORT_F(GP(char), p, 4) = lbl_8036B2B0; fn_80119EA8(p + 8); PORT_F(S32, p, 0xf0) = b; return p; }
