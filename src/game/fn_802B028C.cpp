#include "port/types.h"
#include "game/vtab.h"
struct O { char a[2]; S16 h2; char b[4]; U32 fl; S32 v0c; S32 v10; };
extern "C" int Animation__TryLoop(O* o)
{
    if (o) {
        if (o->fl & 2) {
            if (o->h2 > 0) {
                if (o->v0c) return 0;
            }
        }
    }
    o->v0c = o->v10;
    return 1;
}
