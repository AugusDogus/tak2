#include "port/types.h"
#include "game/vtab.h"
extern "C" float ts_PopFloat(void* o, int ch);
struct Sub0 { char d[0xa0]; VS8(a) VS7(b) virtual void Refresh(); virtual void SetValue(float v); };
struct Gb { char d[0x40c]; Sub0 s[1]; };   // slots 15, 16
// Sets the value of the owner's sub-object (+0x40c) when it is active (+0x4b0), else stores it at +0x4dc.
extern "C" void Floater__SetSpeed(char* o, int ch)
{
    float f = ts_PopFloat(o, ch);
    Gb* g = PORT_F(Gb*, o, 0xc8);
    if (PORT_F(S32, g, 0x4b0)) {
        g->s[0].Refresh();
        g->s[0].SetValue(f);
    } else {
        PORT_F(F32, g, 0x4dc) = f;
    }
}
