#include "port/types.h"
extern "C" {
char* fn_80264C58(int a, int b);
int fn_8026849C(void* p);
}
// Resolves the entry and queries it (0 when none).
extern "C" int fn_80264A80(int a, int b)
{
    char* r = fn_80264C58(a, b);
    return r ? fn_8026849C(r) : 0;
}
