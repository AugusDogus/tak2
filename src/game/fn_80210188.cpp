#include "port/types.h"
// Static initialisation: +/- infinity as float bit patterns, priority 0xffff.
extern "C" float kFloatMax;
extern "C" float kFloatMin;
inline float Bits(int i) { return *(F32*)&i; }
extern "C" void fn_80210188(int init, int prio)
{
    if (prio == 0xffff && init) {
        kFloatMax = Bits(0x7f800000);
        kFloatMin = Bits(0xff800000);
    }
}
