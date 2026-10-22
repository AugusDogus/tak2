#include "port/types.h"
struct O { GP(void) a; char pad[8]; S32 c; };
extern "C" int fn_801CB550(void*, int, int, int);
extern "C" int fn_801CB364(O* o, int x, int y, int pa6)
{
    void* a = o->a;
    if (!y) y = o->c;
    return fn_801CB550(a, x, y, pa6);
}
