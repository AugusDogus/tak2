#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
int fn_801EA1A8(char* g, S32* w, float f1, float f2);   // w by address (its definition takes int*)
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to the result of fn_801EA1A8 for the channel integer (passed by address) and two channel floats.
extern "C" void fn_801DD354(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    PORT_TEMP0(S32, w);   // bound to a const int& parameter (guest stack on the host)
    w = v;
    int r = fn_801EA1A8(PORT_F(GP(char), o, 0xc8), &w, b, a);
    fn_802AB564(o, ch, r);
}
