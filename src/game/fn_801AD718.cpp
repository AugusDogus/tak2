#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS8(a) VS2(b) virtual void F(int, int, int, int); };
extern "C" void fn_801AD718(V* p, int a, int b, int c) { p->F(PORT_F(S32, p, 0x5c), a, b, c); }
