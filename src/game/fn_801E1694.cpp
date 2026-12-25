#include "port/types.h"
extern "C" { char* ts_PopActor(void* a, void* b, int c); int ts_PopInt(void* a, void* b); }
struct X { char pad[0x80]; GP(U16) p; };
extern "C" void Actor__ClearInstanceU16Flags(void* a, void* b) {
    X* x = (X*)ts_PopActor(a, b, 0);
    unsigned short m = ts_PopInt(a, b);
    U16* p = x->p;
    p[1] = p[1] & ~m;
}
