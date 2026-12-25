// The constructor of BoneChain: an empty chain without a name.
#include "game/functions.h"
#include "game/chain.h"
#include "game/offset.h"

extern "C" { extern char BoneChain__vtable[]; }  // vtable of BoneChain

extern "C" BoneChain* BoneChain__ctor(BoneChain* self)
{
    OFF(char*, self, 0x34) = BoneChain__vtable;
    self->child = 0;
    self->name = 0;
    self->count = 0;
    self->links = 0;
    return self;
}
