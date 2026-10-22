#include "port/types.h"
struct W5 { S32 w[5]; };
typedef void (*Fn)(int, int, int, W5*, int);
struct R { Fn fn; S32 a; GP(W5) dst; W5 d; U16 fl; U16 x22; char pad[4]; U16 x28; };
struct R2 { Fn fn; S32 a; GP(W5) dst; S32 w0, w1, f14, w3, w4; U16 x20, x22; char pad[4]; S16 x28; };
struct Sb { char pad[0x18]; S32 f18; };
struct O { U32 n; GP(Sb) s; GP(R2) r; };
extern "C" {
void fn_802B0010(void*, int);
void fn_802ADA04(Sb*);
}
extern "C" void fn_802AFA00(O* o)
{
    int any = 0;
    unsigned i = 0;
    R2* r = o->r;
    if (i < o->n) {
        do {
            if (r->fn) {
                unsigned short fl = r->x20;
                if (fl & 1) {
                    unsigned f14 = r->f14;
                    if (!(f14 & 0x22)) {
                        short h = r->x28;
                        if (h <= 0) {
                            r->x20 = fl & 0xfffe;
                            r->f14 = f14 & ~0xa;
                        } else {
                            unsigned short s = r->x22;
                            r->f14 = f14 | 0xa;
                            r->x28 = h - s;
                            *(U16*)((char*)r + 0xe) = h;
                        }
                    } else
                        r->x20 = fl & 0xfffe;
                }
                if (r->x20 & 2) {
                    if (r->x20 & 4)
                        r->f14 = r->f14 | 0x8000;
                    else
                        r->f14 = r->f14 & 0xffff7fff;
                    any = 1;
                    r->fn(r->a, o->s ? (int)o->s : 0, (unsigned char)i, (W5*)&r->w0, (short)r->x22);
                }
                if (r->dst && !(r->x20 & 1)) {
                    *r->dst = *(W5*)&r->w0;
                } else
                    fn_802B0010(&r->w0, (short)r->x22);
            }
            i++;
            r = (R2*)((char*)r + 0x2c);
        } while (i < o->n);
    }
    if (any || o->s->f18)
        fn_802ADA04(o->s);
}
