#include "port/types.h"
static inline void Set(char* q, char* o) { PORT_F(GP(char), q, 0x28) = o; if (o) PORT_F(U32, o, 0x10c) |= 0x10000; }
extern "C" char* fn_8014687C(char* p) { char* q = PORT_F(GP(char), p, 0); if (PORT_F(GP(char), q, 0x64d8)) Set(q, PORT_F(GP(char), q, 0x64d8)); else Set(q, PORT_F(GP(char), q, 0x64dc)); return p + 8; }
