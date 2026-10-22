#include "port/types.h"
extern "C" {
void fn_8006CBE0(void*, unsigned);
void fn_8006D520(void*, int);
}
struct Game { char pad[0x3e4]; U32 n; };
// Run fn_8006CBE0 for every entry, then fn_8006D520(g, 1).
extern "C" void fn_8006D18C(Game* g)
{
    for (unsigned i = 0; i < g->n; i++) fn_8006CBE0(g, i);
    fn_8006D520(g, 1);
}
