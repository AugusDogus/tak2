#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct S { S32 a, b, c, d, e; };
struct G { char pad[0x40]; S32 p40; char pad1[0x18]; S s5c; S32 p70; S s74; };
extern "C" {
extern G lbl_803D6A08;
void* memset(void*, int, unsigned);
void fn_801BAC74(void*);
void* fn_801BA0CC(int, int);
void fn_8029A754(void);
}
extern "C" void fn_8029B6DC(int a, int b, int c, int d, int e)
{
    G* g = &lbl_803D6A08;
    if (g->p40 && g->p40 == g->p70) {
        g->p40 = 0;
        memset(&g->s5c, 0, 0x14);
    }
    g = &lbl_803D6A08;
    if (g->p70) fn_801BAC74((void*)g->p70);
    int n = a + b + c + d + e;
    g->p70 = 0;
    g->s74.a = a;
    g->s74.b = b;
    g->s74.c = e;
    g->s74.d = c;
    g->s74.e = d;
    if (n) {
        int p = (int)fn_801BA0CC(n * 4, 8);
        g->p70 = p;
        if (!g->p40) {
            g->s5c = g->s74;
            g->p40 = p;
            fn_8029A754();
        }
    }
}
