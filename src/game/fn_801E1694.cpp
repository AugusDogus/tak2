#include "port/types.h"
extern "C" { char* fn_801D5FBC(void* a, void* b, int c); int fn_802AB650(void* a, void* b); }
struct X { char pad[0x80]; GP(U16) p; };
extern "C" void fn_801E1694(void* a, void* b) {
    X* x = (X*)fn_801D5FBC(a, b, 0);
    unsigned short m = fn_802AB650(a, b);
    U16* p = x->p;
    p[1] = p[1] & ~m;
}
