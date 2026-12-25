#include "port/types.h"
struct P { char pad[0xc9]; unsigned char c9; };
struct S { U16 n; U16 s2; GP(P) p; S32 i8; S32 ic; S32 i10; S32 i14; S32 i18; };
struct O { char pad[0x2c]; GP(S) s; };
extern "C" {
extern char lbl_803831D4[];
void* MemAlloc(int, int);
int Database__FindObjectInLoadedFiles(int, void*, int);
void fn_802829CC(P*, P*, int, int, S32*);
unsigned short fn_80282EC0(int);
}
extern "C" int fn_80282594(O* o, P* p)
{
    int zero = 0;
    int local = 0;
    int n = p->c9;
    p->c9 = 0;
    if (n <= 0) n = 1;
    S* s = (S*)MemAlloc(0x1c, 8);
    s->n = n;
    s->p = p;
    s->i10 = zero;
    s->i14 = zero;
    s->i8 = Database__FindObjectInLoadedFiles(0x101, lbl_803831D4, 0);
    s->ic = Database__FindObjectInLoadedFiles(0x103, lbl_803831D4, 0);
    s->i18 = zero;
    fn_802829CC(p, p, 0, n, &local);
    int r = fn_80282EC0(local);
    if (r <= 0) r = 1;
    s->s2 = r;
    o->s = s;
    return 1;
}
