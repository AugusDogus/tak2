#include "port/types.h"
extern "C" int fn_80070940(void*);
struct Obj { char pad[0x18]; virtual void v0(); virtual void v1(); virtual int Count(); };
struct Game { char pad[0x38f4]; GP(Obj) extra; };
// fn_80070940(g) plus the extra object's count, if any.
extern "C" int fn_80070948(Game* g)
{
    int n = fn_80070940(g);
    if (g->extra) n += g->extra->Count();
    return n;
}
