#include "port/types.h"
extern "C" {
extern S32 lbl_80405858;
void fn_802C0A90(int);
}
extern "C" void fn_802B23A0(int v)
{
    if (v != lbl_80405858) fn_802C0A90(v);
}
