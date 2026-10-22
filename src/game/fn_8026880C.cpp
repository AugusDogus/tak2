#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x54]; VS8(a) VS2(b) virtual void Apply(); };   // vptr at +0x54, slot 10
// Stores the value (+0x40) and runs the virtual.
extern "C" void fn_8026880C(char* o, float f)
{
    PORT_F(F32, o, 0x40) = f;
    ((Ob*)o)->Apply();
}
