#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802AB86C(void* o, int i, int n);
int fn_802AB73C(void* o, int i, S32* out);
}
extern "C" int fn_802ABB4C(void* o, int i, int n, S32* out)
{
    fn_802AB86C(o, i, n);
    return fn_802AB73C(o, i, out);
}
