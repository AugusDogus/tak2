#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_804056E8;
extern F32 lbl_8037CC40[];
void fn_8020B0E4(void* o, int a, int b);
}
struct Sub { char d[0x18]; VS1(a) virtual void Go(int g, int a, int b); };   // slot 1, vptr at +0x18
// Releases the pending effect (+0x518) through the sub-object at +0x194, runs the update and clears the vector at +0x64 when the state at +0x538 is set.
extern "C" void fn_801E84A4(char* o, int a, int b)
{
    if (PORT_F(S32, o, 0x518)) {
        int g = lbl_804056E8;
        if (g) ((Sub*)(o + 0x194))->Go(g, 0, 0);
        PORT_F(S32, o, 0x518) = 0;
    }
    fn_8020B0E4(o, a, b);
    if (PORT_F(S32, o, 0x538)) {
        PORT_F(S32, o, 0x538) = 0;
        char* v = o + 0x64;
        float k = lbl_8037CC40[0];
        PORT_F(F32, o, 0x64) = k;
        PORT_F(F32, v, 4) = k;
        PORT_F(F32, v, 8) = k;
    }
}
