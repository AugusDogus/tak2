#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS8(a) VS6(b) virtual void F(int); };
extern "C" void fn_801ADA0C(V* p) { p->F(PORT_F(S32, p, 0x5c)); }
