#include "port/types.h"
extern "C" {
extern S32 lbl_80405FE4;
extern S32 lbl_80405FE8;
void fn_8023E708(S32*);
void fn_802567B8(S32*);
}
// Static initialisation: two small-data objects, priority 0xffff.
extern "C" void fn_802577F8(int init, int prio)
{
    if (prio == 0xffff && init) {
        fn_8023E708(&lbl_80405FE4);
        fn_802567B8(&lbl_80405FE8);
    }
}
