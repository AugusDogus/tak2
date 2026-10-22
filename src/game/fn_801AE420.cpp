#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xe8]; VS5(a) virtual void F(int, int); };
extern "C" void fn_801AE420(V* p, int c) { if (c) PORT_F(S32, p, 0x44f8) = 0; p->F(0, 0); }
