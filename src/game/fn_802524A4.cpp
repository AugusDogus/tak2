#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80252460(void* o);
void fn_8023D11C(void* o, int a, int b);
int fn_80252468(void* o);
}
// Forwards the offset argument (plus the base) and finishes.
extern "C" int fn_802524A4(char* o, int a, int b)
{
    a += fn_80252460(o);
    fn_8023D11C(o, a, b);
    return fn_80252468(o);
}
