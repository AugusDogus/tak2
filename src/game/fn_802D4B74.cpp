#include "port/types.h"
struct Widget { GP(Widget) parent; char pad[0x10c]; S32 depth; };
// Draw depth: sum over the parent chain of (depth + 100), at most 0xffff.
extern "C" int Sphere__GetAccumulatedLayer(Widget* w)
{
    int d = 0;
    for (; w; w = w->parent) {
        int v = w->depth + 100;
        d += v;
    }
    if (d > 0xffff) d = 0xffff;
    return d;
}
