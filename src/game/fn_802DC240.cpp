#include "port/types.h"
extern "C" void CMenuItem_dtor(void* o, int a);
struct IB { char d[0x198]; virtual ~IB(); };
struct Item : IB { char rest[0x540 - 0x19c]; };
struct O { char d[0x19c]; Item items[12]; ~O() {} };
extern "C" void fn_802DC240(O* o, int a) { o->~O(); CMenuItem_dtor(o, a); }
