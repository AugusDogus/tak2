#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
float ts_PopFloat(void* o, int ch);
void fn_801E5D38(char* e, F32* v);
}
struct V3 { F32 x, y, z; };
// Passes a channel vector (x first) to fn_801E5D38 for the entry.
extern "C" void Mover__SetSeatOffset(char* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    float x = ts_PopFloat(o, ch);
    float y = ts_PopFloat(o, ch);
    float z = ts_PopFloat(o, ch);
    V3 v;
    V3* pv = &v;
    v.x = x;
    pv->y = y;
    pv->z = z;
    fn_801E5D38(e, &v.x);
}
