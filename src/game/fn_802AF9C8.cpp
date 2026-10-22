#include "port/types.h"
#include "game/vtab.h"
struct P { S32 v0; S32 v4; GP(void) v8; };
extern "C" { void fn_801BAC74(void* p); }
extern "C" void fn_802AF9C8(P* p)
{
    fn_801BAC74(p->v8);
    fn_801BAC74(p);
}
