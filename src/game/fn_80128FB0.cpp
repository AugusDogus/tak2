#include "port/types.h"
extern "C" char lbl_8036BB68[];
extern "C" void fn_8012A4C8(char*, int, int);
extern "C" char* fn_80128FB0(char* p, int a, int b) { fn_8012A4C8(p, a, b); PORT_F(S32, p, 0xf4) = b; PORT_F(GP(char), p, 4) = lbl_8036BB68; return p; }
