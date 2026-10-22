#include "port/types.h"
struct O { char pad[0x2c]; F32 f2c; F32 f30; };
extern "C" {
extern F32 lbl_803852D4[];
extern F32 lbl_803852D8[];
extern F32 lbl_803852DC[];
extern F32 lbl_803852E0[];
extern F32 lbl_803852E4[];
void fn_802CE0D4(void*);
float fn_802DBEA0(void*);
float fn_802DBF10(void*);
float fn_802D8A90(void*);
void fn_802D309C(void*, float, float);
void fn_802D3004(void*, float, float);
void fn_802D8B30(void*, float, float);
void fn_802D8B10(void*, float);
void fn_802D8B20(void*, float);
}
extern "C" void fn_802D08C0(char* o)
{
    char* a = o + 0x1a0;
    fn_802CE0D4(o);
    char* p = o + 0x5c80;
    char* q = o + 0x5e6c;
    float h = fn_802DBEA0(a);
    float w = fn_802DBF10(a);
    float s = fn_802D8A90(o + 0x2d14);
    w = w + w;
    float y = ((O*)o)->f30;
    float h2 = h + h;
    float t = s * lbl_803852D4[0];
    float x = ((O*)o)->f2c;
    y = y - w;
    y = y - t;
    x = x - h2;
    fn_802D309C(p, lbl_803852D8[0], lbl_803852D8[0]);
    float k = lbl_803852D8[0];
    fn_802D3004(p, x * k + h, y * k + s);
    fn_802D8B30(p, lbl_803852DC[0], y);
    fn_802D8B10(p, x);
    fn_802D8B20(p, k);
    fn_802D309C(q, k, lbl_803852E0[0]);
    fn_802D3004(q, x * lbl_803852E4[0] + h, ((O*)o)->f30);
}
