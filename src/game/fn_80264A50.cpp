#include "port/types.h"
extern "C" char* fn_80264C58(int a, int b);
// True when the lookup succeeds.
extern "C" int fn_80264A50(int a, int b)
{
    return fn_80264C58(a, b) != 0;
}
