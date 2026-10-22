#include "port/types.h"
// Static initialisation: +/- infinity as float bit patterns, priority 0xffff.
extern "C" float lbl_80405FA8;
extern "C" float lbl_80405FAC;
inline float Bits(int i) { return *(F32*)&i; }
extern "C" void fn_80210188(int init, int prio)
{
    if (prio == 0xffff && init) {
        lbl_80405FA8 = Bits(0x7f800000);
        lbl_80405FAC = Bits(0xff800000);
    }
}
