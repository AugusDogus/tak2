#include "port/types.h"
extern "C" {
void fn_801BF34C(void*, S32*);
void fn_802B58C4(void*, float, S32*);
}
extern "C" void fn_801BDB9C(void* a, void* b, float v)
{
    int t[2];
    fn_801BF34C(b, t);
    fn_802B58C4(a, v, t);
}
