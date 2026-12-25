#include "port/types.h"
extern "C" {
extern S32 gCollision;
int ts_PopInt(void* o, int ch);
int fn_8021D2EC(int g, int v, int flag);
}
// Calls fn_8021D2EC with the global, the channel value and flag 0.
extern "C" int Collision__DisableLayer(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    return fn_8021D2EC(gCollision, v, 0);
}
