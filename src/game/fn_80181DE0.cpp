#include "port/types.h"
struct O { char pad[0x60]; S32 a[1]; };
extern "C" void fn_80181DE0(O* o, int i, int v) { o->a[i] = v; }
