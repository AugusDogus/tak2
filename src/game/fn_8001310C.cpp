#include "port/types.h"
extern "C" int ts_PopInt(void*, void*);

// Script (S32* p, v): *p = (v != 0).
extern "C" void DisableSplinePath(char* a, void* b) {
    S32* p = PORT_PTR(S32, ts_PopInt(a, b));
    *p = ts_PopInt(a, b) ? 1 : 0;
}
