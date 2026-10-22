#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual void Call(GP(char)*); };
extern "C" void fn_8010F520(char* p, char* v) { V* o = PORT_F(GP(V), p, 0x3e8); GP(char) x = v; o->Call(&x); if (x) PORT_F(U32, x, 0x10c) |= 0x10000; }
