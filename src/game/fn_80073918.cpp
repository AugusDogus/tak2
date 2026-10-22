#include "port/types.h"
struct Block { S32 key; U32 flags; S32 total; };
struct Actor { char pad[0x108]; S32 key; };
// Find the saved data block with this actor's key (blocks are 0x60 + data bytes long).
extern "C" Block* fn_80073918(void* o, unsigned n, Block* b, Actor* x)
{
    for (unsigned i = 0; i < n; i++) {
        if (x->key == b->key) return b;
        b = (Block*)((char*)b + (b->total + 0x60));
    }
    return 0;
}
