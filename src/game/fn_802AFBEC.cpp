#include "port/types.h"
struct W5 { S32 w[5]; };
struct R { S32 a; S32 b; S32 c; W5 d; U16 fl; U16 x22; U32 x24; U16 x28; char pad[2]; };
struct O { U32 n; char pad[4]; GP(R) r; };
extern "C" short fn_802B01FC(void*, int);         // returns the (adjusted) id stored at +0x22
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=7,a3=5,a4=77,a5=0x92200000,a6=10,a7=9,a8=1 PPC_POKE=0x92000000=3,0x92000008=0x92100000,0x92100000=0,0x92100008=0x0,0x92100020=0x00020000,0x92100024=0,0x9210002c=5,0x92100034=0x92200000,0x9210004c=0x00060000,0x92100050=20,0x92100058=9,0x92100060=0x92300000,0x92100078=0x00000000,0x9210007c=3,0x92200000=11,0x92200004=12,0x92200008=13,0x9220000c=14,0x92200010=15
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=5,a4=77,a5=0x0,a6=10,a7=9,a8=0 PPC_POKE=0x92000000=3,0x92000008=0x92100000,0x92100000=0,0x92100008=0x0,0x92100020=0x00020000,0x92100024=0,0x9210002c=5,0x92100034=0x92200000,0x9210004c=0x00060000,0x92100050=20,0x92100058=9,0x92100060=0x92300000,0x92100078=0x00000000,0x9210007c=3,0x92200000=11,0x92200004=12,0x92200008=13,0x9220000c=14,0x92200010=15
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=2,a3=7,a4=77,a5=0x92200000,a6=1,a7=9,a8=1 PPC_POKE=0x92000000=3,0x92000008=0x92100000,0x92100000=0,0x92100008=0x0,0x92100020=0x00020000,0x92100024=0,0x9210002c=5,0x92100034=0x92200000,0x9210004c=0x00060000,0x92100050=20,0x92100058=9,0x92100060=0x92300000,0x92100078=0x00000000,0x9210007c=3,0x92200000=11,0x92200004=12,0x92200008=13,0x9220000c=14,0x92200010=15
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=7,a3=0,a4=77,a5=0x0,a6=100,a7=9,a8=0 PPC_POKE=0x92000000=3,0x92000008=0x92100000,0x92100000=0,0x92100008=0x0,0x92100020=0x00020000,0x92100024=0,0x9210002c=5,0x92100034=0x92200000,0x9210004c=0x00060000,0x92100050=20,0x92100058=9,0x92100060=0x92300000,0x92100078=0x00000000,0x9210007c=3,0x92200000=11,0x92200004=12,0x92200008=13,0x9220000c=14,0x92200010=15
// ppcdiff-plain: off random record counts and null record arrays (step limit, writes near address 0); steered runs build the records
extern "C" void fn_802AFBEC(O* o, unsigned mask, int a, int b, W5* c, unsigned d, int e, int f)
{
    R* base = o->r;
    if (c)
        e = fn_802B01FC(c, e);
    unsigned i = 0;
    unsigned bit = 1;
    int off = 0;
    R* p = base;
    if (i < o->n) {
        do {
            if (bit & mask) {
                R* r = (R*)((char*)base + off);
                if (p->a == 0 || !(p->x24 < d)) {
                    if (!(p->a == a && p->c == (int)PORT_ADDR(c))) {
                        p->fl = 1;
                        p->x28 = 0x14;
                    }
                    r->a = a;
                    r->b = b;
                    unsigned short old = r->fl;
                    r->x24 = d;
                    unsigned short nf = old & 0xfffb;
                    r->c = (int)PORT_ADDR(c);
                    r->x22 = e;
                    r->fl = nf;
                    if (f) {
                        if (!(old & 2))
                            r->fl = nf | 4;
                        r->fl = r->fl | 2;
                    } else
                        r->fl = old & 0xfff9;
                    if (c)
                        r->d = *c;
                }
            }
            i++;
            off += 0x2c;
            p++;
            bit = bit << 1;
        } while (i < o->n);
    }
}
