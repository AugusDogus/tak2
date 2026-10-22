#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x54]; VS8(a) virtual void A(); virtual void B(); virtual void C(); };   // vptr at +0x54, slots 8, 9, 10
// Runs the three updates.
extern "C" void fn_80268C7C(char* o)
{
    ((Ob*)o)->A();
    ((Ob*)o)->B();
    ((Ob*)o)->C();
}
