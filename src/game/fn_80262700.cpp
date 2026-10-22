#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_804057A0;
extern F32 lbl_80381BFC[];
void fn_80314AEC(void* h, int v);
}
// Stores the value at +4 and sets the handle's volume from it; returns 1.
extern "C" int fn_80262700(char* o, float f)
{
    char* c = PORT_F(char*, o, 0x1c);
    PORT_F(F32, o, 4) = f;
    char* h = PORT_F(char*, c, 8);
    if (h) fn_80314AEC(h, (int)((f * lbl_804057A0) * lbl_80381BFC[0] + lbl_80381BFC[0]));
    return 1;
}
