#include "port/types.h"
extern "C" int fn_802AB650(void*, void*);

// Script (S32* p, v): *p = (v != 0).
extern "C" void fn_8001310C(char* a, void* b) {
    S32* p = PORT_PTR(S32, fn_802AB650(a, b));
    *p = fn_802AB650(a, b) ? 1 : 0;
}
