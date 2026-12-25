#include "port/types.h"
#include "game/vtab.h"
struct V { virtual void F(int); };
extern "C" void MemberFunctorCallback(int a, int b, V* c) { if (c) c->F(b); }
