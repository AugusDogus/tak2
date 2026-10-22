#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80274F60(int kind, int b, int a, int c);
int fn_80275B34(void* p, int v);
}
// Looks up the resource and forwards it with the value; 0 when absent.
// kind narrowed here (clrlwi 16)
extern "C" int fn_80272C78(int a, int v, int kind, int b)
{
    char* p = fn_80274F60((unsigned short)kind, b, a, 0);
    int r = 0;
    if (p) r = fn_80275B34(p, v);
    return r;
}
