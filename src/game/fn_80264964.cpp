#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80264C58(int a, int b);
void fn_80268768(void* e, float a, float b);
}
// Forwards the two floats to the entry when it resolves; returns whether it did.
extern "C" int fn_80264964(int a, int b, float x, float y)
{
    char* r = fn_80264C58(a, b);
    if (!r) return 0;
    fn_80268768(r, x, y);
    return 1;
}
