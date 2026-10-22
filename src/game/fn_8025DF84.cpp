#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382A20[];
extern F32 lbl_80381974[];
}
// Constructor: stores the owner, the table pointer and the float defaults.
extern "C" char* fn_8025DF84(char* o, int a)
{
    PORT_F(S32, o, 0) = a;
    PORT_F(char*, o, 0x24) = lbl_80382A20;
    char* v = o + 4;
    char* w = o + 0x14;
    float k = lbl_80381974[0];
    PORT_F(F32, o, 4) = k;
    PORT_F(F32, v, 4) = k;
    PORT_F(F32, v, 8) = k;
    PORT_F(F32, o, 0x10) = k;
    PORT_F(F32, o, 0x14) = k;
    PORT_F(F32, w, 4) = k;
    PORT_F(F32, w, 8) = k;
    PORT_F(F32, o, 0x20) = k;
    return o;
}
