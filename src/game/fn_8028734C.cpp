#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0x82000000,a1+0x38=0x00010000
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0,a1+0x38=0x00010000
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0x82000000,a1+0x38=0x00020000
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0x82000000,a1+0x38=0x00040000
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0x82000000,a1+0x38=0x00030000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" { void fn_8029B3C8(void* p, int a); void fn_80277718(void* p, int a); void fn_8028BEF8(void* p); void fn_80294BF0(void* p); void fn_8028A934(void* p); void fn_801BBB44(void* l, void* n); void fn_801BBC00(void* l, void* n); extern char lbl_803D61F4[]; extern char lbl_803D61E8[]; }
struct S { S32 c0; char pad[0x48]; GP(char) p4c; };
struct P { char pad[0xa8]; GP(void) pa8; };
extern "C" void fn_8028734C(char* s) {
    unsigned short h = *(U16*)(s + 0x38);
    int k = h & 0xf;
    if (k == 2) { fn_80294BF0(*(GP(char)*)(s + 0x4c)); *(S32*)(s + 0x4c) = 0; }
    else if (k == 4) { fn_8028A934(*(GP(char)*)(s + 0x4c)); *(S32*)(s + 0x4c) = 0; }
    else if (k == 1) {
        fn_8029B3C8(*(GP(char)*)(s + 0x4c) + 8, 0);
        P* p = *(GP(P)*)(s + 0x4c);
        if (p->pa8) fn_80277718(p->pa8, 3);
        fn_8028BEF8(*(GP(char)*)(s + 0x4c));
        *(S32*)(s + 0x4c) = 0;
    }
    int z = 0;
    *(U16*)(s + 0x38) = z;
    *(S32*)s = z;
    fn_801BBB44(lbl_803D61F4, s);
    fn_801BBC00(lbl_803D61E8, s);
}
