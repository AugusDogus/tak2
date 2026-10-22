#include "port/types.h"
#include "game/vtab.h"
struct P { S32 v0; GP(void) v4; S32 v8; GP(void) vc; };
extern "C" {
void fn_802AF9C8(void* p);
void fn_801BAC74(void* p);
}
extern "C" void fn_802B0D28(P* p)
{
    if (p) {
        fn_802AF9C8(p->v4);
        fn_801BAC74(p->vc);
        fn_801BAC74(p);
    }
}
