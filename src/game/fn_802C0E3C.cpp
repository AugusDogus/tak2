#include "port/types.h"
#include "game/vtab.h"
struct Q { char a[0x2c]; GP(void) p2c; S32 v30; };
struct O { GP(Q) q; };
extern "C" { void DCFlushRange(void* p, int n); }
extern "C" void fn_802C0E3C(O* o)
{
    DCFlushRange(o->q->p2c, o->q->v30);
}
