// The box around a bone chain and the chains that hang from it.
#include "game/functions.h"
#include "game/chain.h"

// Grows the box from lo to hi by a chain and those below it, or sets it to their box if grow is 0.
extern "C" void BoneChain__GetBounds(BoneChain* self, Vec3f* lo, Vec3f* hi, int grow)
{
    if (self->child) {
        BoneChain__GetBounds(self->child, lo, hi, grow);
        grow = 1;
    }
    if (grow) {
        *lo = Min(*lo, self->bounds.lo);
        *hi = Max(*hi, self->bounds.hi);
    } else {
        *lo = self->bounds.lo;
        *hi = self->bounds.hi;
    }
}
