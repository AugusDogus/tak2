#include "port/types.h"
struct State { S32 dirty; S32 value; S32 locked; };
extern "C" State gRenderStateCache[31];       // render state entries
extern "C" void fn_802B20BC(void);
// Set entry i to v (clean).
extern "C" void fn_802B20C0(int i, int v)
{
    State* s = &gRenderStateCache[i];
    s->value = v;
    s->dirty = 0;
    fn_802B20BC();
}
