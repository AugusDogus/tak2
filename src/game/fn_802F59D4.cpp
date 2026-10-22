#include "port/types.h"
extern "C" void fn_802F68A8(void* a, void* b);
struct O { GP(void) a; GP(void) b; };
extern "C" void fn_802F59D4(O* o) { if (o->b) { fn_802F68A8(o->a, o->b); o->b = 0; } }
