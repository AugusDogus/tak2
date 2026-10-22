#include "port/types.h"
extern "C" {
void fn_801BF34C(void*, S32*);
void fn_802B5854(void*, void*, S32*);
}
extern "C" void fn_801BDA74(void* a, void* b, void* c)
{
    int t[2];
    fn_801BF34C(c, t);
    fn_802B5854(a, b, t);
}
