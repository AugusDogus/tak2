#include "port/types.h"
extern "C" { extern char lbl_80386BA0[]; void fn_802CC34C(void* o); void fn_802D208C(void* p); void fn_802D9A8C(void* p); void fn_802C8158(void* p); void fn_802D2190(void* a, void* b); void fn_802D2230(void* a, void* b); void fn_802D3EEC(void* a, int b); }
extern "C" char* fn_802CC79C(char* o) {
    char* s14 = o + 0x14;
    fn_802CC34C(o);
    char* s1b0 = o + 0x1b0;
    *(GP(char)*)(o + 0x10) = lbl_80386BA0;
    char* s2f20 = o + 0x2f20;
    char* s5c90 = o + 0x5c90;
    fn_802D208C(s14);
    char* s5e2c = o + 0x5e2c;
    char* s636c = o + 0x636c;
    fn_802D9A8C(s1b0);
    fn_802D9A8C(s2f20);
    fn_802D208C(s5c90);
    fn_802C8158(s5e2c);
    fn_802C8158(s636c);
    fn_802D208C(o + 0x68ac);
    fn_802D2190(s2f20, s14);
    fn_802D2230(s2f20, s1b0);
    fn_802D2230(s2f20, s5c90);
    fn_802D2230(s2f20, s636c);
    fn_802D2230(s5c90, s5e2c);
    fn_802D3EEC(s14, 0);
    int z = 0;
    *(S32*)(o + 0x6a48) = z;
    *(S32*)(o + 0x6a4c) = z;
    *(S32*)(o + 0x6a58) = z;
    return o;
}
