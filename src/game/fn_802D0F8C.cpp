#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802D8A88(void* p, float f);
void fn_802D8ADC(void* p, float f);
}
extern "C" void fn_802D0F8C(char* o, float a, float b)
{
    char* p = o + 0x6f28;
    int n = 4;
    do {
        fn_802D8A88(p, a);
        fn_802D8ADC(p, b);
        p += 0x540;
    } while (--n);
}
