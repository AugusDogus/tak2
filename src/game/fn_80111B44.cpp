#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS5(a) virtual void F(); };
struct P { char pad[0x32c]; S32 i; char pad2[0xdc]; GP(V) o[8]; };
extern "C" void fn_80111B44(P* p) { p->o[p->i]->F(); }
