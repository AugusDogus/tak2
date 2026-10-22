#include "port/types.h"
extern "C" {
int fn_80299860(int);
int fn_80299838(int);
void fn_80068360(void*);
}
struct Game { char pad[0x3a4]; S32 pending; GP(void) a; S32 b; S32 c; };
// Request a level change: refused while busy; queued when a target is given, else immediate.
extern "C" void fn_800682D0(Game* g, void* a, int b, int c)
{
    if (a && fn_80299860(0)) return;
    if (fn_80299838(0)) return;
    g->a = a;
    g->b = b;
    g->c = c;
    if (a) g->pending = 1;
    else fn_80068360(g);
}
