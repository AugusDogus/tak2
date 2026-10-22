#include "port/types.h"
extern "C" {
int fn_80070940(void*);
int fn_80070948(void*);
}
struct Obj { char pad[0x18]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void Add(int, int); };
struct Game { char pad[0x38f4]; GP(Obj) extra; };
// Forward (a + base, b) to the extra object, then recount.
extern "C" void fn_800709A4(Game* g, int a, int b)
{
    if (g->extra) g->extra->Add(a + fn_80070940(g), b);
    fn_80070948(g);
}
