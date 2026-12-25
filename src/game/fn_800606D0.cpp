#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Sphere__EnsureAnimSet(void*, int);
void* fn_802D8B5C(void*, float, float, float, float, float, int);   // text style ctor
void fn_802D83EC(void*, void*);
void fn_802D8A88(void*, float);
void fn_802D8ADC(void*, float);
void CMenuItem_SetSize(void*, float, float);
void fn_802D3024(void*, float, float);
void fn_802D3494(void*, float, float, float, float);
}
struct Style { char d[0x4c]; };
// Element caption: hidden, new style, size and placement (owns its literals).
extern "C" void fn_800606D0(char* s)
{
    char* t = s + 0x12f4;
    Sphere__EnsureAnimSet(t, -1);
    fn_802D83EC(t, fn_802D8B5C(new Style, 0.5f, 1.0f, 0.5f, 60.0f, 0.0f, 1));
    fn_802D8A88(t, 80.0f);
    fn_802D8ADC(t, -4.0f);
    CMenuItem_SetSize(t, 0.5f, 0.5f);
    fn_802D3024(t, 0.5f, 0.35f);
    fn_802D3494(t, 1.0f, 1.0f, 1.0f, 0.0f);
}
