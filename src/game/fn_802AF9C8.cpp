#include "port/types.h"
#include "game/vtab.h"
struct P { S32 v0; S32 v4; GP(void) v8; };
extern "C" { int MemFree(void* p); }
extern "C" void fn_802AF9C8(P* p)
{
    MemFree(p->v8);
    MemFree(p);
}
