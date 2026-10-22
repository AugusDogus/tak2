#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; };
extern "C" int fn_802D9808(O* o)
{
    return o->v0 ^ 1;
}
