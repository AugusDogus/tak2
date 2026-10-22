#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80405790;
void fn_80312E90(void* h, float f);
}
// Stores the value (+0xc) and sets the handle's rate to value / scale; returns 1.
extern "C" int fn_80262888(char* o, int v)
{
    char* c = PORT_F(char*, o, 0x1c);
    PORT_F(S32, o, 0xc) = v;
    char* h = PORT_F(char*, c, 8);
    if (h) fn_80312E90(h, (float)v / lbl_80405790);
    return 1;
}
