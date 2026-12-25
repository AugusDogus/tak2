#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xc]; VS8(a) VS4(b) virtual void F(int, int, int); };
extern "C" void MemoryCard__WriteFile(V* p, int a, int b) { p->F(PORT_F(S32, p, 0x5c), a, b); }
