#include "port/types.h"
extern "C" void fn_802CD700(void* o, int a);
struct IB { char d[0x198]; virtual ~IB(); };
struct Item1 : IB { char rest[0x1ec - 0x19c]; };
struct Item2 : IB { char rest[0x540 - 0x19c]; };
struct O { char d[0x5c80]; Item1 a[8]; Item2 b[4]; ~O() {} };
extern "C" void fn_802DC4E0(O* o, int a) { o->~O(); fn_802CD700(o, a); }
