#include "port/types.h"
extern "C" char* fn_8010F4E0(char*);
extern "C" int fn_80125D98(char* p) { char* r = fn_8010F4E0(PORT_F(GP(char), p, 0)); PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x28) = r; if (r) PORT_F(U32, r, 0x10c) |= 0x10000; return PORT_F(S32, p, 0x18c); }
