#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
void fn_80206750(char* e, F32* v);
}
struct V3 { F32 x, y, z; };
// Passes a vector read from the channel (z first) to fn_80206750 for the entry.
extern "C" void Simple__SetRotVel(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    fn_80206750(ts_PopActor(o, ch, 0), &v.x);
}
