#include "port/types.h"
extern "C" char* fn_801535D4(char* p) { char* o = PORT_F(GP(char), p, 0xc); PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x28) = o; if (o) PORT_F(U32, o, 0x10c) |= 0x10000; return p + 0x58; }
