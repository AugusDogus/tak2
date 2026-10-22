#include "port/types.h"
extern "C" char lbl_8036B168[];
extern "C" void fn_800DA96C(char*);
extern "C" char* fn_800DA920(char* p, int a, int b) { PORT_F(GP(char), p, 0x120) = lbl_8036B168; PORT_F(S32, p, 0) = b; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0x11c) = a; fn_800DA96C(p); return p; }
