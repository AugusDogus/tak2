#include "port/types.h"
struct Big { char d[0x53c]; };
extern "C" {
extern F32 lbl_8038523C[];
char* fn_802CE21C(void*, int);
void fn_802D3EEC(void*, int);
void fn_802D7018(void*, int);
void fn_802D309C(void*, float, float);
void fn_802D2230(void*, void*);
void fn_802D32EC(void*, float, float, float, float);
void fn_802CC428(void*, void*);
}
struct O { char pad[0xaa8c]; F32 a[8]; };
extern "C" void fn_802CE8B8(char* o, int a, int b)
{
    char* n = fn_802CE21C(new Big, b);
    if (n) {
        char* p = n + 0x18;
        fn_802D3EEC(p, 0);
        fn_802D7018(p, a);
        fn_802D309C(p, lbl_8038523C[0], lbl_8038523C[0]);
        fn_802D2230(o + 0x1a0, p);
        O* q = (O*)o;
        if (n == *(GP(char)*)(o + 0xaa84)) fn_802D32EC(p, q->a[4], q->a[5], q->a[6], q->a[7]);
        else fn_802D32EC(p, q->a[0], q->a[1], q->a[2], q->a[3]);
    }
    fn_802CC428(o + 0xaa70, n);
}
