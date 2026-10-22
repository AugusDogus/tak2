#include "port/types.h"
#include "game/vtab.h"
struct B { VS1(a) virtual void F(int, int, char*); };
struct V : B { char pad[4]; S32 n8, nc; };
extern "C" int fn_8030708C(V* p, char* q) { if (PORT_F(S32, q, 0xc)) { for (int i = 0; i < p->nc; i++) p->F(PORT_F(S32, q, 4), i, q + 0x10); } else { for (int i = 0; i < p->n8; i++) p->F(i, PORT_F(S32, q, 8), q + 0x10); } return 1; }
