#include "port/types.h"
struct O { char pad[0x2c]; F32 f2c; F32 f30; };
extern "C" {
void fn_802CE0D4(void*);
float fn_802DBEA0(void*);
float fn_802DBF10(void*);
float fn_802D8A90(void*);
void CMenuItem_SetSize(void*, float, float);
void CMenuItem_SetPos(void*, float, float);
void fn_802D8B30(void*, float, float);
void fn_802D8B10(void*, float);
void fn_802D8B20(void*, float);
}
extern "C" void fn_802D08C0(O* o)
{
    char* a = (char*)o + 0x1a0;
    fn_802CE0D4(o);
    char* p = (char*)o + 0x5c80;
    char* q = (char*)o + 0x5e6c;
    float h = fn_802DBEA0(a);
    float w = fn_802DBF10(a);
    float s = fn_802D8A90((char*)o + 0x2d14);
    float y = o->f30 - (w + w) - s * 0.8f;
    float x = o->f2c - (h + h);
    CMenuItem_SetSize(p, 0.5f, 0.5f);
    CMenuItem_SetPos(p, x * 0.5f + h, y * 0.5f + s);
    fn_802D8B30(p, 0.0f, y);
    fn_802D8B10(p, x);
    fn_802D8B20(p, 0.5f);
    CMenuItem_SetSize(q, 0.5f, 1.0f);
    CMenuItem_SetPos(q, x * 0.25f + h, o->f30);
}
