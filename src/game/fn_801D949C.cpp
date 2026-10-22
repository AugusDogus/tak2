#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_80206750(char* e, F32* v);
}
struct V3 { F32 x, y, z; };
// Passes a vector read from the channel (z first) to fn_80206750 for the entry.
extern "C" void fn_801D949C(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    fn_80206750(fn_801D5FBC(o, ch, 0), &v.x);
}
