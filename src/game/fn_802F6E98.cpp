#include "port/types.h"
struct O { char pad[0x10]; S32 a; S32 b; };
extern "C" void fn_802F6E98(O* o, int v) { int t = o->a - o->b; o->a = v; o->b = v - t; }
