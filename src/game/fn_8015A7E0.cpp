#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" void fn_8015A7E0(char* p, V3* v) { unsigned i = PORT_F(U32, p, 0x208); ((V3*)(p + 0x1c0))[i] = *v; i++; PORT_F(U32, p, 0x208) = i; if (i > 5) PORT_F(U32, p, 0x208) = 0; if (PORT_F(U32, p, 0x20c)++ > 5) PORT_F(U32, p, 0x20c) = 6; }
