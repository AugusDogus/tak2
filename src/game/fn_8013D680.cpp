#include "port/types.h"
extern "C" char lbl_8036C6C0[];
extern "C" char lbl_8036C6F0[];
extern "C" void fn_8013D7F8(char*, int);
extern "C" char* fn_8013D680(char* p, int a) { PORT_F(GP(char), p, 0) = lbl_8036C6C0; PORT_F(GP(char), p, 8) = lbl_8036C6F0; char* b = p + 8; char* c = b + 8; PORT_F(S32, b, 8) = 2; PORT_F(GP(char), c, 0x20) = p + 0x38; PORT_F(GP(char), c, 0x24) = p + 0x5c; PORT_F(S32, p, 4) = 0; fn_8013D7F8(b, a); return p; }
