#include "port/types.h"
#include "game/vtab.h"
struct V { VS8(a) VS2(b) virtual void F(int); };
extern "C" void fn_801AEBB8(V* p) { p->F(0); }
