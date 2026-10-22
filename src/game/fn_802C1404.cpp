#include "port/types.h"
inline void* operator new(unsigned, void* p) { return p; }
struct E { char c[4]; E() {} };
struct C { E a[8]; E b[8]; E c[8]; E d[4]; C() {} };
extern "C" void fn_802C1404(void* o) { new (o) C; }
