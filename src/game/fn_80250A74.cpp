#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x30]; VS8(a) VS8(b) VS8(c) VS1(d) virtual void A(float f); virtual void B(float f); virtual void C(float f); };   // slots 25, 26, 27
// Runs three updates with the time step.
extern "C" void fn_80250A74(char* o, float f)
{
    ((Ob*)o)->A(f);
    ((Ob*)o)->B(f);
    ((Ob*)o)->C(f);
}
