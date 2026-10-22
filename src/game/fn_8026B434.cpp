#include "port/types.h"
extern "C" {
extern char lbl_803821B8[], lbl_803821A0[], lbl_80382188[], lbl_80382170[], lbl_80382158[];
extern GP(char) lbl_80405FEC;
extern GP(char) lbl_80405FF0;
extern GP(char) lbl_80405FF4;
extern GP(char) lbl_80405FF8;
extern GP(char) lbl_80405FFC;
}
// Static initialisation: five table pointers, priority 0xffff.
extern "C" void fn_8026B434(int init, int prio)
{
    if (prio == 0xffff && init) {
        lbl_80405FEC = lbl_803821B8;
        lbl_80405FF0 = lbl_803821A0;
        lbl_80405FF4 = lbl_80382188;
        lbl_80405FF8 = lbl_80382170;
        lbl_80405FFC = lbl_80382158;
    }
}
