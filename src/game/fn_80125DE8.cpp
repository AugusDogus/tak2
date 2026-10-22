#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS2(a) virtual void F(); };
extern "C" void fn_80125DE8(char* p) { V* v = (V*)(p + 8); PORT_F(GP(V), p, 0x190) = v; v->F(); }
