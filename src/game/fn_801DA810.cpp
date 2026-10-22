#include "port/types.h"
extern "C" {
extern S32 lbl_8040594C;
float fn_802AB6B8(void* o, int ch);
int fn_802E8418(int g, int h, float a, float b);
}
// Passes the two channel floats (second first) with a global and the owner's handle (+0x3f4) to fn_802E8418.
extern "C" int fn_801DA810(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    return fn_802E8418(lbl_8040594C, PORT_F(S32, PORT_F(char*, o, 0xc8), 0x3f4), b, a);
}
