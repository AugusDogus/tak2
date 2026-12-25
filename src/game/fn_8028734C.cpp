#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0x82000000,a1+0x38=0x00010000
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0,a1+0x38=0x00010000
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0x82000000,a1+0x38=0x00020000
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0x82000000,a1+0x38=0x00040000
// ppcdiff-run: PPC_POKE=a1+0x4c=0x81000000,0x810000a8=0x82000000,a1+0x38=0x00030000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct P { char pad[8]; char body[0xa0]; GP(void) pa8; };
struct S { S32 c0; char pad[0x34]; U16 h38; char pad3a[0x12]; GP(P) p4c; };
extern "C" {
extern char lbl_803D61F4[];
extern char lbl_803D61E8[];
void fn_8029B3C8(void* p, int a);
void fn_80277718(void* p, int a);
void fn_8028BEF8(void* p);
void fn_80294BF0(void* p);
void fn_8028A934(void* p);
void fn_801BBB44(void* l, void* n);
void fn_801BBC00(void* l, void* n);
}
extern "C" void fn_8028734C(S* s) {
    switch (s->h38 & 0xf) {
    case 1:
        fn_8029B3C8(s->p4c->body, 0);
        if (s->p4c->pa8) fn_80277718(s->p4c->pa8, 3);
        fn_8028BEF8(s->p4c);
        s->p4c = 0;
        break;
    case 2:
        fn_80294BF0(s->p4c);
        s->p4c = 0;
        break;
    case 4:
        fn_8028A934(s->p4c);
        s->p4c = 0;
        break;
    }
    int z = 0;
    s->c0 = z;
    s->h38 = z;
    fn_801BBB44(lbl_803D61F4, s);
    fn_801BBC00(lbl_803D61E8, s);
}
