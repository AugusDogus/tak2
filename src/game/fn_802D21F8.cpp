#include "port/types.h"
struct Widget { GP(Widget) parent; char pad[0x190]; S32 valid; };
// Invalidate the parent chain.
extern "C" void fn_802D21F8(Widget* w)
{
    if (w->parent) {
        w->parent->valid = 0;
        fn_802D21F8(w->parent);
    }
}
