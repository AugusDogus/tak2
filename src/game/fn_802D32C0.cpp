#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x50]; F32 f50, f54, f58, f5c; };
extern "C" void Sphere__CopyColor(O* d, O* s)
{
    if (!s) return;
    d->f50 = s->f50;
    d->f54 = s->f54;
    d->f58 = s->f58;
    d->f5c = s->f5c;
}
