#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" V3* fn_8010099C(V3*, char*);
extern "C" void fn_80100900(char* p) { V3 t; fn_8010099C(&t, p); PORT_F(V3, p, 0x10) = t; F32* s = (F32*)(PORT_F(GP(char), p, 0x34) + 0x58); ((F32*)&t)[0] = s[0]; ((F32*)&t)[1] = s[1]; ((F32*)&t)[2] = s[2]; PORT_F(V3, p, 0x1c) = t; PORT_F(F32, p, 0x38) = PORT_F(F32, PORT_F(GP(char), p, 0x34), 0x36c); }
