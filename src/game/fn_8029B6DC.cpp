#include "port/types.h"
struct S { S32 a, b, c, d, e; };
struct G { char pad[0x40]; S32 p40; S32 p44; S s48; S s5c; S32 p70; S s74; };
extern "C" {
extern G lbl_803D6A08;
void* memset(void*, int, unsigned);
int MemFree(void*);
void* MemAlloc(int, int);
void SceneMgr__LayoutBuckets(void);
}
extern "C" void fn_8029B6DC(int a, int b, int c, int d, int e)
{
    G* g = &lbl_803D6A08;
    if (g->p40 && g->p40 == g->p70) {
        g->p40 = 0;
        memset(&g->s5c, 0, 0x14);
    }
    G* h = &lbl_803D6A08;
    if (h->p70) MemFree((void*)h->p70);
    h->p70 = 0;
    h->s74.a = a;
    h->s74.b = b;
    h->s74.c = e;
    h->s74.d = c;
    h->s74.e = d;
    int n = a + b + c + d + e;
    if (n) {
        h->p70 = (int)MemAlloc(n * 4, 8);
        if (!h->p40) {
            h->p40 = h->p70;
            h->s5c = h->s74;
            SceneMgr__LayoutBuckets();
        }
    }
}
