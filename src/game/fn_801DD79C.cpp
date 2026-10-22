#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
float fn_802AB6B8(void* o, int ch);
void fn_801E5D38(char* e, F32* v);
}
struct V3 { F32 x, y, z; };
// Passes a channel vector (x first) to fn_801E5D38 for the entry.
extern "C" void fn_801DD79C(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    float x = fn_802AB6B8(o, ch);
    float y = fn_802AB6B8(o, ch);
    float z = fn_802AB6B8(o, ch);
    V3 v;
    V3* pv = &v;
    v.x = x;
    pv->y = y;
    pv->z = z;
    fn_801E5D38(e, &v.x);
}
