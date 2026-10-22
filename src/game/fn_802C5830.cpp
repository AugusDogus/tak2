#include "port/types.h"
#include "game/vtab.h"
extern "C" { void fn_8030C3B8(char* d, int a, int b); }
extern "C" char* fn_802C5830(int unused, char* d, int a, int b)
{
    fn_8030C3B8(d, a, b);
    return d;
}
