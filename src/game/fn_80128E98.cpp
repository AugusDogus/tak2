#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS7(a) virtual void F(int); };
extern "C" void fn_80128E78(V*);
extern "C" void fn_80128E98(V* p, int a, int b) { if (!b) p->F(a); fn_80128E78(p); }
