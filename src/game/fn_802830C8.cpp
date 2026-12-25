#include "port/types.h"
extern "C" { void Database__FixupPointerArray(void* o); int Database__GetObjectName(void* x); int Database__FindInCurrentFile(int a, int b, int c); void* dblGetItem(void* o, int i); void Database__FixupChunk98Element(void* a, int p); }
struct X { char pad[2]; U16 h2; S32 p4; };
struct O { U16 h0; };
extern "C" int Database__LoadChunk98(O* o, X* x, GP(void)* out1, S32* out2) {
    Database__FixupPointerArray(o);
    int p = Database__FindInCurrentFile(0x22, Database__GetObjectName(x), 0);
    if (!p) p = Database__FindInCurrentFile(0x23, Database__GetObjectName(x), 0);
    unsigned short i = 0;
    while (i < o->h0) {
        void* e = dblGetItem(o, i);
        Database__FixupChunk98Element(e, p);
        i = i + 1;
    }
    x->h2 = x->h2 & ~1;
    *out1 = o;
    *out2 = x->p4;
    return 1;
}
