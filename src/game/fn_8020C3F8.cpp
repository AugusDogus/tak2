#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_8037EC80[]; }
struct Sub { char d[0x14]; VS8(a) virtual void V8(float f); virtual void V9(float f); };   // vptr at +0x14, slot 9
// Calls slot 9 of the object at +4 with the constant.
extern "C" void fn_8020C3F8(char* o)
{
    PORT_F(Sub*, o, 4)->V9(lbl_8037EC80[0]);
}
