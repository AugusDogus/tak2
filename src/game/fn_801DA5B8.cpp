#include "port/types.h"
extern "C" {
extern F32 lbl_8037C988[];
char* ts_PopActor(void* o, int ch, int stop);
}
struct V3 { F32 x, y, z; };
// Clears the entry's target point (+0x3dc) to the default and marks it unset (+0x3d8).
extern "C" void Simple__ClearCarrierOrientToBone(void* o, int ch)
{
    char* e = ts_PopActor(o, ch, 0);
    V3* p = (V3*)(e + 0x3dc);
    float k = lbl_8037C988[0];
    p->x = k;
    p->y = k;
    p->z = k;
    PORT_F(S32, e, 0x3d8) = 0;
}
