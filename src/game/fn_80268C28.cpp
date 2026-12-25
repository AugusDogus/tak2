#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802627C4(void* c, float f);
struct Ob { char d[0x54]; VS7(a) virtual float Get(); };   // vptr at +0x54, slot 7
// Pushes the virtual's value to the member (+8) when present.
extern "C" void Voice__ApplyPitch(char* o)
{
    char* c = PORT_F(char*, o, 8);
    if (c) {
        float v = ((Ob*)o)->Get();
        fn_802627C4(c, v);
    }
}
