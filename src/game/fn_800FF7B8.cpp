#include "port/types.h"
extern "C" char PathCamera__vtable[];
extern "C" char* PathCamera__ctor(char* p) { PORT_F(GP(char), p, 0xc) = PathCamera__vtable; PORT_F(F32, p, 0x10) = 2.0f; PORT_F(F32, p, 0x14) = 10.0f; PORT_F(F32, p, 0x18) = 0.0f; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0x40) = 0; PORT_F(S32, p, 0x20) = 0; PORT_F(S32, p, 0x24) = 0; return p; }
