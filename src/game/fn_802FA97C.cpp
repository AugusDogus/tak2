#include "port/types.h"
extern "C" int MemFree(void* p);
struct O { char pad[0x44]; GP(void) a; GP(void) b; };
extern "C" void fn_802FA97C(O* o) { MemFree(o->a); MemFree(o->b); }
