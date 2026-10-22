#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS8(a) VS8(b) VS8(c) VS2(d) virtual void F(int, int); };
extern "C" void fn_801AED3C(V* p, int a) { p->F(PORT_F(S32, p, 0x5c), a); }
