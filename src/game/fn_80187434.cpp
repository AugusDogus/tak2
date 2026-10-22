#include "port/types.h"
struct O;
typedef void (O::*PM)();
struct V6 { S32 v[6]; };
struct C { S32 busy; char pad[4]; GP(O) o; PM m; V6 v; };
extern "C" void fn_80187434(C* p, V6* out) { if (!p->busy) (p->o->*p->m)(); *out = p->v; }
