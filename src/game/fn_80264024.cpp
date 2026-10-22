#include "port/types.h"
extern "C" char* fn_80264C58(int, int);
extern "C" char* fn_80264024(int pa3, int pa4)
{
    char* r = fn_80264C58(pa3, pa4);
    if (r == 0) return 0;
    return r;
}
