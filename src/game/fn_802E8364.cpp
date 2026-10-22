#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802E8700(void* o, int a);
extern "C" int fn_802E8364(void* o, S32* p)
{
    int v = *p;
    if (v) {
        fn_802E8700(o, v);
        *p = 0;
    }
    return 1;
}
