#include "port/types.h"
#include "game/vtab.h"
extern "C" { void vsprintf(char* d, int a, int b); }
extern "C" char* fn_802C5830(int unused, char* d, int a, int b)
{
    vsprintf(d, a, b);
    return d;
}
