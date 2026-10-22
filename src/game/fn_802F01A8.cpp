#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x1c]; S32 v1c; GP(char) p20; S32 v24; };
extern "C" void fn_802EEDB8(void* a, char* b, int c);
extern "C" void fn_802F01A8(void* a, O* o)
{
    if (o->v1c == 0) {
        fn_802EEDB8(a, o->p20, o->v24);
        o->v1c = 1;
    }
}
