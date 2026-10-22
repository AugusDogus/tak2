#include "port/types.h"
struct O { GP(F32) v; F32 n; };
extern "C" {
extern const F32 lbl_8038A1B0[];
extern const F32 lbl_8038A1B4[];
extern const F32 lbl_8038A1B8[];
extern const F32 lbl_8038A1BC[];
extern const F32 lbl_8038A1C0[];
void fn_801BAC74(void*);
F32* fn_801BA0CC(int, int);
void fn_802F3DB4(void*); // out a1=0x3000
float fn_802F4430(void*, float, float);
}
extern "C" void fn_802EA668(O* o, float range, int n)
{
    char state[0x3840];
    if (o->v)
        fn_801BAC74(o->v);
    o->v = fn_801BA0CC(n * 4, 8);
    fn_802F3DB4(state);
    float step_n = (float)(n - 1);
    o->n = step_n;
    float x = lbl_8038A1B0[0];
    float mx = lbl_8038A1B4[0];
    float mn = lbl_8038A1B8[0];
    float step = range / step_n;
    int i;
    if (n > 0) {
        int cnt = n;
        int off = 0;
        do {
            float v = fn_802F4430(state, x, range);
            *(F32*)((char*)o->v + off) = v;
            float c = *(F32*)((char*)o->v + off);
            if (!(c <= mx))
                mx = c;
            if (!(c >= mn))
                mn = c;
            x += step;
            off += 4;
        } while (--cnt);
    }
    float d = mx - mn;
    float mid = d * lbl_8038A1BC[0] + mn;
    float k = lbl_8038A1C0[0] / d;
    if (n > 0) {
        int cnt = n;
        int off = 0;
        do {
            float v = *(F32*)((char*)o->v + off);
            *(F32*)((char*)o->v + off) = (v - mid) * k;
            off += 4;
        } while (--cnt);
    }
}
