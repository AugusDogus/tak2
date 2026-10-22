#include "port/types.h"
extern "C" void fn_801BAC74(void* p);
struct O { char pad[0x44]; GP(void) a; GP(void) b; };
extern "C" void fn_802FA97C(O* o) { fn_801BAC74(o->a); fn_801BAC74(o->b); }
