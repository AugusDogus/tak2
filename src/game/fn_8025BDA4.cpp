#include "port/types.h"
struct O { char pad[0x180]; GP(void) h; };
extern "C" int fn_8025F1E8(void*, int, int, int);
extern "C" int fn_8025BDA4(O* o, int pa4, int pa5, int pa6)
{
    int r;
    if (o->h) r = fn_8025F1E8(o->h, pa4, pa5, pa6);
    else r = 0;
    return r;
}
