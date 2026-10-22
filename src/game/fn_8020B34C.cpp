#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern S32 lbl_80405BF4, lbl_80405BC8, lbl_80405BE4; }
struct Ob { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS7(g) virtual int Flags(); };   // slot 55
struct Pr { S32 w; S32 pad; S32 m; S32 pad2; S32 m2; };
// Builds the flag word of the object (+0x14) from the virtual flags, the state at +0x37c / +0x258 and the global masks.
extern "C" void fn_8020B34C(char* o)
{
    int f = ((Ob*)o)->Flags();
    Pr p;
    p.w = 0;
    if (f & 1) p.w = PORT_F(S32, o, 0x37c);
    if (f & 2) p.w |= lbl_80405BF4;
    if (f & 4) p.w |= lbl_80405BC8;
    if (PORT_F(S32, o, 0x258)) p.w |= lbl_80405BC8;
    int m = PORT_F(S32, o, 0x37c) & lbl_80405BE4;
    int w = p.w | m;
    p.m = m;
    p.m2 = m;
    p.w = w;
    PORT_F(S32, o, 0x14) = w;
}
