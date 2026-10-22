#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the length of a 2D channel vector.
struct V2 { F32 x, y; float Len() const { return fn_8018CF54(x * x + y * y); } };
extern "C" void fn_801E0E78(char* o, int ch)
{
    V2 v;
    V2* pv = &v;
    v.x = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, v.Len());
}
