#include "port/types.h"
#include "game/vtab.h"
extern "C" {
double fn_8018F6F8(const char* a);   // atof: a string (was declared int: a truncated pointer on the host; 2026-10-07)
}
struct O { S32 v0; GP(char) v4; };
extern "C" float fn_802D6988(O* o)
{
    return (float)fn_8018F6F8(o->v4);
}
