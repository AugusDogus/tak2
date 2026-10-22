#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_80262684(void* o, float f);
int fn_80262700(void* o, float f);
}
// Applies both values; true when both succeeded.
extern "C" int fn_80262758(char* o, float a, float b)
{
    int x = fn_80262684(o, a);
    int y = fn_80262700(o, b);
    return (x != 0) & (y != 0);
}
