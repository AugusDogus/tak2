#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_8037CE80[]; extern F32 lbl_8037CE84[]; }
struct Own { VS8(a) VS6(b) virtual char* Target(); };   // sub-object at +0x190, slot 14
// Returns the value clamped to the upper limit: argument + target scale * constant - second argument.
extern "C" float fn_801FCC18(char* o, float a, float b)
{
    a = PORT_F(F32, ((Own*)(o + 0x190))->Target(), 0x18) * lbl_8037CE80[0] + a;
    a = a - b;
    if (a > lbl_8037CE84[0]) a = lbl_8037CE84[0];
    return a;
}
