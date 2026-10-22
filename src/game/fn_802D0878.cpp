#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802D8A88(void* p, float);
void fn_802D8ADC(void* p, float f);
}
extern "C" void fn_802D0878(char* o, float a, float b)
{
    char* p = o + 0x61b4;
    fn_802D8A88(p, a);
    fn_802D8ADC(p, b);
}
