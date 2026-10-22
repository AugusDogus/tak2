#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS6(g) virtual int Busy(); };   // slot 54
// Returns the override at +0x1f8 when set, else the mode: 0 inactive, 2 transition, 0 when +0x3b8 is set, 5 busy / 7 idle.
extern "C" int fn_801E8554(char* o)
{
    int v = PORT_F(S32, o, 0x1f8);
    if (v == -1) {
        if (PORT_F(S32, o, 0x250)) {
            if (PORT_F(S32, o, 0x538)) return 2;
            int f = 1;
            if (PORT_F(S32, o, 0x3b8) == 0) f = 0;
            if (!f) {
                if (((Ob*)o)->Busy()) return 5;
                return 7;
            }
        }
        return 0;
    }
    return v;
}
