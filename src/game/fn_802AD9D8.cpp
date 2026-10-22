#include "port/types.h"
#include "game/vtab.h"
struct E { char a[0xe0]; };
struct O { U16 n; char a[0xe]; GP(E) p; };
extern "C" E* fn_802AD9D8(O* o, unsigned i)
{
    if (o) {
        if (i < o->n) return (E*)((char*)o->p + i * 0xe0);
    }
    return 0;
}
