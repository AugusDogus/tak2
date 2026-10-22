#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802D8A88(void* p, float);
void fn_802D8ADC(void* p, float f);
void fn_802D8B20(void* p, float f);
}
extern "C" void fn_802C8C60(char* o, int i, float a, float b, float c)
{
    char* p = (char*)(i * 0x540);
    p += (long)o;   // (long): 32-bit on the console, pointer-sized on the host (was (int): truncated the host pointer)
    p += 0x4e4;
    fn_802D8A88(p, a);
    fn_802D8ADC(p, b);
    fn_802D8B20(p, c);
}
