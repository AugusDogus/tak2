#include "port/types.h"
struct O { S32 pad; U16 h; };
extern "C" void fn_802BF038(int, int);
extern "C" void fn_802C04FC(O* o)
{
    fn_802BF038(o->h, 0);
    o->h = 0;
}
