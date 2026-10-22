#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x8040596C=0x81000000,0x81000028=1,a1+0x68=3,a1+0x6c=-1
// ppcdiff-run: PPC_POKE=0x8040596C=0x81000000,0x81000028=1,a1+0x68=3,a1+0x6c=7
// ppcdiff-run: PPC_POKE=0x8040596C=0x81000000,0x81000028=1,a1+0x68=1
// ppcdiff-run: PPC_POKE=0x8040596C=0x81000000,0x81000028=0
// ppcdiff-run: PPC_FEWVALS=2
extern "C" {
extern GP(char) lbl_8040596C;
extern char lbl_80404830[];
extern char lbl_803D5FB8[];
int fn_802BDA0C(char* s, char* t, int n);
int fn_802BE000(char* s, int h, char* t, int n);
void fn_802BE2F8(char* s, int a, int b, char* t, float f);
}
struct G { char pad[0x28]; S32 v; };
struct O { char pad[0x68]; S32 n; S32 h; };
extern "C" void fn_802F6560(O* o, int a, int b, float f) {
    if (((G*)lbl_8040596C)->v && o->n > 1) {
        int n = o->n;
        char* s;
        if (o->h == -1) o->h = fn_802BDA0C(s = (char*)o + 0x4c, lbl_80404830, (n & 0x7fff) << 1);
        else o->h = fn_802BE000(s = (char*)o + 0x4c, o->h, lbl_80404830, (n & 0x7fff) << 1);
        fn_802BE2F8(s, a, b, lbl_803D5FB8, f);
    }
}
