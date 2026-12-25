// The box around a bone chain and the chains that hang from it.
#define OWNS_80253DD4
#include "game/functions.h"
#include "game/chain.h"

// If grow is 0, the box in lo and hi is replaced, otherwise extended.
extern "C" void fn_802595E4(BoneChain* chain, Vec3f* lo, Vec3f* hi, int grow)
{
    if (chain->child) {
        fn_802595E4(chain->child, lo, hi, grow);
        grow = 1;
    }
    if (grow) {
        *lo = Min(*lo, chain->lo);
        *hi = Max(*hi, chain->hi);
    } else {
        *lo = chain->lo;
        *hi = chain->hi;
    }
}
