#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80262684(void* c, float f);
struct Ob { char d[0x54]; VS6(a) virtual float Get(); };   // vptr at +0x54, slot 6
// Pushes the virtual's value to the member (+8) when present.
extern "C" void fn_80268B18(char* o)
{
    char* c = PORT_F(char*, o, 8);
    if (c) {
        float v = ((Ob*)o)->Get();
        fn_80262684(c, v);
    }
}
