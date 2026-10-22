#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS6(a) virtual void F(int); };
extern "C" char lbl_8036C720[];
extern "C" void fn_80161F8C(char* p, int f) { V* o = PORT_F(GP(V), p, 0x154); PORT_F(GP(char), p, 4) = lbl_8036C720; if (o) o->F(3); PORT_F(S32, p, 0x154) = 0; if (f & 1) delete p; }
