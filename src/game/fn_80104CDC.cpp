#include "port/types.h"
extern "C" char BoardCamera__vtable[];
extern "C" int fn_80104D2C(char*);
extern "C" char* BoardCamera__ctor(char* p) { PORT_F(GP(char), p, 0xc) = BoardCamera__vtable; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0x10) = 0; fn_80104D2C(p); return p; }
