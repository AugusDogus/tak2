#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
struct I3 { S32 a, b, c; };
struct Body { I3 a; I3 b; F32 f; char pad[8]; F32 m[9]; I3 c; };
struct SE { Body b; S32 pad; };
struct DE { char pad[8]; Body b; };
struct Dst { char pad[8]; GP(DE) arr; U32 n; };
extern "C" { void fn_802C36F4(void*, int); void* fn_802C3650(void*, int, int); }
struct Obj { GP(void) vp; GP(Dst) d; char pad[0x24]; };
// vptr at +0 (base with only virtuals), table pointer at +4
struct SB { VS8(a) VS6(b) virtual int V14(); };
struct S : SB { GP(Dst) d; };
struct Blk { char d[0x18]; };
extern "C" int fn_801B47B4(S* s, char* srcp, int n) {
    if (s->d) fn_802C36F4(s->d, 3);
    if (!srcp) { s->d = 0; return 1; }
    int sz = s->V14();
    s->d = (Dst*)fn_802C3650(new Blk, sz, n);
    Dst* d = s->d;
    if (!d) return 0;
    d->n = n;
    SE* src = (SE*)(srcp + 4);
    for (unsigned i = 0; i < (unsigned)n; i++) {
        Body& o = d->arr[i].b;
        Body& e = src[i].b;
        o.a.a = e.a.a; o.a.c = e.a.c; o.a.b = e.a.b;
        o.b = e.b;
        o.f = e.f;
        o.m[0] = e.m[0]; o.m[1] = e.m[1]; o.m[2] = e.m[2]; o.m[3] = e.m[3]; o.m[4] = e.m[4];
        o.m[5] = e.m[5]; o.m[6] = e.m[6]; o.m[7] = e.m[7]; o.m[8] = e.m[8];
        o.c = e.c;
    }
    return 1;
}
