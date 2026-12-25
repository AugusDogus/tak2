#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8037CBC0[];
void CSimple_UpdateCollisionMask(void* o);
void fn_80207B68(void* o);
}
struct Ob { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS6(g) virtual int Busy(); };   // slot 54
// Starts the object when idle and the timers say so; otherwise falls back to fn_80207B68.
extern "C" void fn_801E4E8C(char* o)
{
    if (!PORT_F(S32, o, 0x500)) {
        int r = 0;
        if (!((Ob*)o)->Busy()) r = PORT_F(S32, o, 0x3b8) == 0;
        if (r) {
            if (PORT_F(F32, o, 0x534) < lbl_8037CBC0[0]) {
                if (PORT_F(F32, o, 0x58c) == lbl_8037CBC0[0]) {
                    if (!PORT_F(S32, o, 0x4b0)) {
                        if (!PORT_F(S32, o, 0x24c)) {
                            PORT_F(S32, o, 0x250) = 1;
                            CSimple_UpdateCollisionMask(o);
                        }
                        return;
                    }
                }
            }
        }
    }
    fn_80207B68(o);
}
