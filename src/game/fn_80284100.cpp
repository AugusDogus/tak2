#include "port/types.h"
extern "C" { int Database__GetObjectName(void* x); int Database__FindInCurrentFile(int a, int b, int c); void Database__FixupPointerArray(void* o); void* dblGetItem(void* o, int i); int PartitionVolume__Fixup(void* a, int p, void* o); }
struct X { char pad[2]; U16 h2; S32 p4; };
struct O { U16 h0; };
extern "C" int PartitionVolume__LoadChunk(O* o, X* x, GP(void)* out1, S32* out2) {
    int r = Database__GetObjectName(x);
    int p = Database__FindInCurrentFile(0x68, r, 0);
    if (!p) return 0;
    int i = 0;
    Database__FixupPointerArray(o);
    while (i < o->h0) {
        void* e = dblGetItem(o, i);
        i++;
        PartitionVolume__Fixup(e, p, o);
    }
    x->h2 = x->h2 & ~1;
    *out1 = o;
    *out2 = x->p4;
    return 1;
}
