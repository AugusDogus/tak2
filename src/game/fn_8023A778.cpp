#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801BCD70(int v);
void fn_801BCE44(int v);
void fn_80249FE8(void* o, float f, int v);
}
struct Ob { char d[0x34]; VS6(a) virtual void Go(); };   // vptr at +0x34, slot 6
// Runs the action once (guarded by +0x188) inside the 0x1e scope; either the virtual (clearing the short at +2 of the record) or fn_80249FE8.
extern "C" void fn_8023A778(char* o, char* p)
{
    int z = PORT_F(S32, o, 0x188);
    if (!z) {
        fn_801BCD70(0x1e);
        if (PORT_F(S32, p, 8) & 0x8000) {
            ((Ob*)o)->Go();
            PORT_F(S16, p, 2) = z;
        } else {
            fn_80249FE8(o, PORT_F(F32, o, 0x180), PORT_F(S32, o, 0x184));
        }
        fn_801BCE44(0x1e);
    }
}
