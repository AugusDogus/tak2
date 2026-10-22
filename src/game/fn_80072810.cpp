#include "port/types.h"
struct Actor { char pad[0x108]; U32 flags; };
struct Rec { char pad[0x50]; S32 mode; };
// Whether the actor is saved in the current mode (flag bit 29, or bit 28 in mode 1).
extern "C" int fn_80072810(Rec* o, Actor* a)
{
    if (o->mode == 0) return (a->flags >> 29) & 1;
    int r = 1;
    if (!(a->flags & 0x10000000)) r = 0;
    return r;
}
