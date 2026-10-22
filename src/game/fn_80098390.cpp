#include "port/types.h"
extern "C" void fn_802AB564(char*, int, char*);
extern "C" void fn_80098390(char* p, int i) { int zero = 0; char* o = (char*)operator new(0x18); int cap = 0x40; int sz = 8; char* d = (char*)operator new[](0x100); PORT_F(GP(char), o, 0) = d; PORT_F(S32, o, 8) = cap; PORT_F(S32, o, 0xc) = sz; PORT_F(S32, o, 4) = zero; PORT_F(S32, o, 0x10) = zero; PORT_F(S32, o, 0x14) = zero; fn_802AB564(p, i, o); }
