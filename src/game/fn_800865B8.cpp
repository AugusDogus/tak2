#include "port/types.h"
#include "game/alloc.h"
struct Arr {
    GP(GP(char)) data; S32 count; S32 cap; S32 grow; S32 clearOnFree; S32 f14;
    Arr(int n, int g, int z) {
        data = new char*[n];
        count = z;
        cap = n;
        grow = g;
        clearOnFree = z;
        f14 = z;
    }
};
struct Owner {
    GP(Arr) list; S32 f4;
    void Init(int n, int f, int z) { list = new Arr(n, n, z); f4 = f; }
};
// Constructor: an 8-entry growable array.
extern "C" Owner* fn_800865B8(Owner* o)
{
    o->Init(8, 1, 0);
    return o;
}
