#include "port/types.h"
extern "C" char lbl_8036D070[];
extern "C" char* fn_80119EA8(char*);
extern "C" char* fn_80152D40(char* p, int a, int b) { PORT_F(S32, p, 0) = a; PORT_F(GP(char), p, 4) = lbl_8036D070; fn_80119EA8(p + 8); PORT_F(S32, p, 0xf0) = b; return p; }
