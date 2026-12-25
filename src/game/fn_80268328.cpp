#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80267DC0(void* o, int a);
struct Ob { char d[0x54]; VS8(a) VS3(b) virtual void Go(); };   // vptr at +0x54, slot 11
// When active (+0x20 == 1) refreshes and runs the virtual.
extern "C" void Voice3D__ApplySpatialization(char* o)
{
    if (PORT_F(S32, o, 0x20) == 1) {
        fn_80267DC0(o, 0);
        ((Ob*)o)->Go();
    }
}
