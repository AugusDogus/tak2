#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" void fn_8023BF5C(V3*, char*, int);
extern "C" V3* fn_8010C2E0(V3* out, char* p) { int b = PORT_F(U8, p, 0x632b); if (b == 0xff) *out = PORT_F(V3, p, 0x34); else fn_8023BF5C(out, p, b); return out; }
