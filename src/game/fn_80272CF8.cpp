#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80272C78(int a, int b, int kind, int c);
// Looks up the resource of kind 0x83.
extern "C" int fn_80272CF8(int a, int b)
{
    return fn_80272C78(a, b, 0x83, 0);
}
