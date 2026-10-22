#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802D8A88(void* p, float);
void fn_802D8ADC(void* p, float f);
}
extern "C" void fn_802D0754(char* o, float a, float b)
{
    char* p = o + 0x5c80;
    fn_802D8A88(p, a);
    fn_802D8ADC(p, b);
}
