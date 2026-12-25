#include "port/types.h"
struct State { S32 dirty; S32 value; S32 locked; };
extern "C" State gRenderStateCache[31];       // render state entries
// Value of entry i.
extern "C" int fn_802B1C34(int i)
{
    State* s = &gRenderStateCache[i];
    return s->value;
}
