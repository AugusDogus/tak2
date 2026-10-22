#include "port/types.h"
extern "C" {
extern S32 lbl_803DC248[];
extern F32 lbl_80385244[];
extern F32 lbl_80385248[];
extern F32 lbl_8038524C[];
extern F32 lbl_80385250[];
extern F32 lbl_80385254[];
extern F32 lbl_80385258[];
extern F32 lbl_8038525C[];
extern F32 lbl_80385260[];
extern F32 lbl_80385264[];
extern F32 lbl_80385268[];
extern F32 lbl_8038526C[];
void fn_802D24E4(void*, int, int, int, int, int);
void fn_802D309C(void*, float, float);
void fn_802D3130(void*, float, float);
void fn_802D3004(void*, float, float);
void fn_802D31F4(void*, int);
void fn_802D3818(void*, int, float, float);
void fn_802D3728(void*, int, float, float, float, float);
void fn_802D259C(void*);
}
extern "C" void fn_802CF558(char* o, int a)
{
    char* p = o + 0x10000;
    *(S32*)(p - 0x554c) = a;
    if (a) {
        char* q = p - 0x58d8;
        fn_802D24E4(q, lbl_803DC248[0], 0x12345678, 0, 1, 1);
        fn_802D309C(q, lbl_80385244[0], lbl_80385244[0]);
        fn_802D3130(q, lbl_80385248[0], lbl_80385248[0]);
        fn_802D3004(q, lbl_8038524C[0], lbl_8038524C[0]);
        fn_802D31F4(q, -0x8c);
        fn_802D3818(q, 1, lbl_8038524C[0], *(F32*)(p - 0x58a8) * lbl_80385244[0]);
        fn_802D3818(q, 2, lbl_8038524C[0], *(F32*)(p - 0x58a8) * lbl_80385250[0]);
        fn_802D3728(q, 0, lbl_80385254[0], lbl_80385258[0], lbl_8038525C[0], lbl_80385260[0]);
        fn_802D3728(q, 1, lbl_80385254[0], lbl_80385258[0], lbl_8038525C[0], lbl_80385260[0]);
        fn_802D3728(q, 2, lbl_80385264[0], lbl_80385268[0], lbl_8038526C[0], lbl_80385260[0]);
        fn_802D3728(q, 3, lbl_80385264[0], lbl_80385268[0], lbl_8038526C[0], lbl_80385260[0]);
    } else {
        fn_802D259C(p - 0x58d8);
    }
}
