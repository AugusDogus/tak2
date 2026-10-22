#include "port/types.h"
extern "C" {
extern char lbl_80386240[];
extern F32 lbl_80385204[];
void fn_802CD674(void*);
void fn_802D6D08(void*);
void fn_802C898C(void*);
void fn_802C8530(void*);
void fn_802D208C(void*);
void fn_802CC34C(void*);
void fn_802CF558(void*, int);
void fn_802CF6D0(void*, int);
void fn_802D2230(void*, void*);
void fn_802CDA1C(void*, float, int);
void fn_802CDD90(void*, float, int);
}
extern "C" char* fn_802CE2C4(char* o)
{
    char* a = o + 0x5c80;
    fn_802CD674(o);
    char* b = o + 0x5e6c;
    char* p = o + 0x10000;
    *(GP(char)*)(o + 0x198) = lbl_80386240;
    char* r26 = p - 0x60f4;
    fn_802D6D08(a);
    char* r27 = p - 0x573c;
    char* q = o + 0x1a0;
    fn_802C898C(b);
    fn_802C8530(r26);
    fn_802D208C(p - 0x58d8);
    fn_802D208C(r27);
    fn_802CC34C(p - 0x5590);
    int zero = 0;
    float f = lbl_80385204[0];
    unsigned top = 0x80000000u;
    *(S32*)(p - 0x54f8) = zero;
    *(S32*)(p - 0x557c) = zero;
    *(S32*)(p - 0x5578) = zero;
    *(S32*)(p - 0x5508) = zero;
    *(S32*)(p - 0x5504) = zero;
    *(U32*)(p - 0x559c) = top;
    *(S32*)(o + 0x19c) = zero;
    *(F32*)(p - 0x5538) = f;
    *(U32*)(p - 0x5544) = top | 2;
    *(S32*)(p - 0x5594) = zero;
    *(S32*)(p - 0x5598) = zero;
    fn_802CF558(o, 1);
    fn_802CF6D0(o, 0);
    fn_802D2230(q, a);
    fn_802D2230(q, r27);
    fn_802D2230(q, r26);
    fn_802D2230(q, b);
    fn_802CDA1C(o, f, 0);
    fn_802CDD90(o, f, 0);
    return o;
}
