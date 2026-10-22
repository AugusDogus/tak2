#include "port/types.h"
extern "C" {
int fn_802646F8(void* o, int);
int fn_80264854(void* o, int a);
}
extern "C" int fn_80264548(char* o, int a)
{
    if (fn_802646F8(o, a) == 0) return fn_80264854(o, a);
    return 0;
}
