// The constructor of BoneChain: an empty chain without a name.
#define OWNS_8023DC40
#include "game/functions.h"
#include "game/chain.h"
#include "game/offset.h"

extern "C" { extern char lbl_80381460[]; }  // vtable of BoneChain

extern "C" BoneChain* BoneChain__ctor_8023E714(BoneChain* self)
{
    OFF(char*, self, 0x34) = lbl_80381460;
    self->child = 0;
    self->name = 0;
    self->count = 0;
    self->links = 0;
    return self;
}
