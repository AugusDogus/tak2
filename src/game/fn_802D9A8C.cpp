#include "port/types.h"
extern "C" {
extern char lbl_803885E8[];
extern char lbl_80385240[];
extern F32 lbl_803854F0[];
extern F32 lbl_803854F4[];
extern F32 lbl_803854F8[];
extern F32 lbl_803854FC[];
void fn_802D208C(void*);
void fn_802D6D08(void*);
void fn_802D2230(void*, void*);
void fn_802D9E84(void*, char*, float, float);
void fn_802D348C(void*, float);
}
extern "C" char* fn_802D9A8C(char* o)
{
    int n = 4;
    char* p = o + 0x4d4;
    fn_802D208C(o);
    *(GP(char)*)(o + 0x198) = lbl_803885E8;
    fn_802D208C(o + 0x19c);
    fn_802D208C(o + 0x338);
    do {
        fn_802D208C(p);
        p += 0x19c;
    } while (n--);
    char* r21 = o + 0xce0;
    char* q = o + 0xe7c;
    n = 4;
    fn_802D208C(r21);
    char* r19 = o + 0x19c;
    char* r22 = o + 0x338;
    char* r25 = o + 0x1688;
    char* r28 = o + 0x1824;
    char* r24 = o + 0x2030;
    char* r27 = o + 0x21cc;
    char* r20 = o + 0x29d8;
    char* r23 = o + 0x2b74;
    do {
        fn_802D208C(q);
        q += 0x19c;
    } while (n--);
    fn_802D208C(r25);
    q = r28;
    n = 4;
    do {
        fn_802D208C(q);
        q += 0x19c;
    } while (n--);
    fn_802D208C(r24);
    q = r27;
    n = 4;
    do {
        fn_802D208C(q);
        q += 0x19c;
    } while (n--);
    fn_802D208C(r20);
    r27 = o + 0x21cc;
    fn_802D6D08(r23);
    r28 = o + 0x1824;
    char* r29 = o + 0xe7c;
    char* r30 = o + 0x4d4;
    fn_802D2230(o, r19);
    int m = 5;
    fn_802D2230(o, r22);
    fn_802D2230(o, r21);
    fn_802D2230(o, r25);
    fn_802D2230(o, r24);
    do {
        fn_802D2230(o, r30);
        r30 += 0x19c;
        fn_802D2230(o, r29);
        r29 += 0x19c;
        fn_802D2230(o, r28);
        r28 += 0x19c;
        fn_802D2230(o, r27);
        r27 += 0x19c;
    } while (--m);
    fn_802D2230(o, r23);
    fn_802D9E84(o, lbl_80385240, lbl_803854F0[0], lbl_803854F4[0]);
    fn_802D348C(r19, lbl_803854F8[0]);
    fn_802D348C(r20, lbl_803854FC[0]);
    float f = lbl_803854F4[0];
    *(F32*)(o + 0x2d6c) = f;
    *(F32*)(o + 0x2d68) = f;
    return o;
}
