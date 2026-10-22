#include "port/types.h"
struct V3i { S32 x, y, z; };
struct ActRec { V3i pos; S32 key; char rest[0x2c - 0x10]; };
struct Actor { char pad[0x108]; S32 key; };
// Find the saved actor record with this actor's key.
extern "C" ActRec* fn_800738E0(void* o, unsigned n, ActRec* r, Actor* x)
{
    for (unsigned i = 0; i < n; i++, r++)
        if (x->key == r->key) return r;
    return 0;
}
