#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the squared length of a 2D channel vector.
extern "C" void fn_801E0EDC(char* o, int ch)
{
    float v[2];
    F32* pv = v;
    v[0] = fn_802AB6B8(o, ch);
    pv[1] = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, v[0] * v[0] + pv[1] * pv[1]);
}
