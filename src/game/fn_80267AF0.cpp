// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_8026865C(void* o, int a);
void fn_80267DC0(void* o, int a);
void* fn_8026837C(void* o);
char* fn_802640DC(void* p);
}
struct Ob { char d[0x54]; VS8(a) VS3(b) virtual void Go(); };   // vptr at +0x54, slot 11
// When active (+0x20 == 1) refreshes, runs the virtual and schedules the next time (a + period); else clears +0x24.
extern "C" void fn_80267AF0(char* o, int a)
{
    fn_8026865C(o, a);
    int t;
    if (PORT_F(S32, o, 0x20) != 1) {
        t = 0;
    } else {
        fn_80267DC0(o, a);
        ((Ob*)o)->Go();
        t = a + PORT_F(S32, fn_802640DC(fn_8026837C(o)), 0x1c);
    }
    PORT_F(S32, o, 0x24) = t;
}
