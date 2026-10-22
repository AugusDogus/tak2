#include "port/types.h"
extern "C" {
void fn_801CD4EC(void* o, int i, int v);
void fn_801CD538(void* o, int id);
}
// Set slot 0 to a, then load the resources for id b.
extern "C" void fn_801CD4A8(void* o, int a, int b)
{
    fn_801CD4EC(o, 0, a);
    fn_801CD538(o, b);
}
