#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92300000 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92200000,0x92200038=1,0x92100030=0x92400000,0x92100008=0x01000000,0x92400004=0,0x92400000=5,0x92300000=8 PPC_RET=fn_802B0228=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92300000 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92200000,0x92200038=1,0x92100030=0x92400000,0x92100008=0x01000000,0x92400004=0,0x92400000=5,0x92300000=8 PPC_RET=fn_802B0228=0,fn_802B028C=1,fn_802AFFB4=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92300000 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92200000,0x92200038=1,0x92100030=0x92400000,0x92100008=0x01000000,0x92400004=0,0x92400000=5,0x92300000=8 PPC_RET=fn_802B0228=0,fn_802B028C=1,fn_802AFFB4=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92300000 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92200000,0x92200038=1,0x92100030=0x92400000,0x92100008=0x01000000,0x92400004=0,0x92400000=5,0x92300000=8 PPC_RET=fn_802B0228=0,fn_802B028C=0
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" { int fn_802B0228(void* p); int fn_802B028C(void* p); unsigned fn_802AFFB4(void* p); }
struct T { char pad[0x38]; S32 f38; };
struct Ob { char pad[8]; signed char b8; char pad2[0x13]; GP(T) p1c; char pad3[0x10]; GP(S32) p30; };
extern "C" int fn_802AA840(char* o, int k, S32* cnt) {
    Ob* e = *(GP(Ob)*)((char*)(int)(GP(Ob)*)(o + 0xf0) + (k << 2));
    int f = 0;
    if (e) { if (e->p1c->f38) { *cnt = *cnt + 4; f = 1; } }
    int idx = e->b8;
    S32* p = e->p30;
    char* g = o + (p[idx] * 0x14 + 0x108);
    unsigned v = p[idx - 1];
    if (fn_802B0228(g) || (fn_802B028C(g) && fn_802AFFB4(g) >= v)) { e->b8 = e->b8 - 2; return 0; }
    *cnt = *cnt - 4;
    if (f) *cnt = *cnt - 4;
    return 1;
}
