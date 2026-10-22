#include "port/types.h"
extern "C" void fn_80146D88(char*);
static inline void Set(char* q, char* o) { PORT_F(GP(char), q, 0x28) = o; if (o) PORT_F(U32, o, 0x10c) |= 0x10000; }
extern "C" char* fn_80146750(char* p) { fn_80146D88(p + 8); char* q = PORT_F(GP(char), p, 0); char* o = PORT_F(GP(char), q, 0x64d8); if (o) Set(q, o); else Set(q, PORT_F(GP(char), q, 0x64dc)); return p + 8; }
