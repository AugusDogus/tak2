#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803819B0[];
float fn_8020CA60(void);
}
// Random value between the signed bytes at +0xa and +0xb, scaled.
extern "C" float fn_8025E4D0(char* o)
{
    float r = fn_8020CA60();
    int a = PORT_F(signed char, o, 0xa);
    int b = PORT_F(signed char, o, 0xb);
    return (r * (float)(b - a) + (float)a) * lbl_803819B0[0];
}
