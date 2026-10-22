#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS8(a) virtual void F(int); };
extern "C" void fn_801AD34C(V* p) { p->F(PORT_F(S32, p, 0x5c)); }
