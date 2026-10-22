#include "port/types.h"
struct O;
typedef void (O::*PM)();
struct V3 { S32 x, y, z; };
struct C { S32 busy; char pad[4]; GP(O) o; PM m; V3 v; };
extern "C" void fn_80185A94(C* p, V3* out) { if (!p->busy) (p->o->*p->m)(); *out = p->v; }
