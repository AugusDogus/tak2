#include "port/types.h"
#include "game/vtab.h"
struct Own { VS8(a) VS6(b) virtual char* Target(); };   // sub-object at +0x190, slot 14
// Returns the value clamped to the upper limit: argument + target scale * constant - second argument.
extern "C" float fn_801FCC18(char* o, float a, float b)
{
    float t = a;
    t += PORT_F(F32, ((Own*)(o + 0x190))->Target(), 0x18) * 1.25f;
    t -= b;
    if (t > 4.0f) t = 4.0f;
    return t;
}
