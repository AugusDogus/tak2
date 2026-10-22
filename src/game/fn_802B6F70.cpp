#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x264]; S32 v264; };
extern "C" void fn_802B6F70(O* o, int on)
{
    if (on) o->v264 = 3;
    else o->v264 = 2;
}
