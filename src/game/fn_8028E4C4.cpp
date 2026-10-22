#include "port/types.h"
struct D { char pad[0x18]; S16 s18; char pad2[0x54 - 0x1a]; U32 f54; };
struct P { char pad[4]; U32 fl; char pad1[4]; GP(D) d; char pad2[0xa8 - 0x10]; U16 h; char pad3[0xc4 - 0xaa]; GP(P) next; };
struct Lst { GP(P) head; S32 a, b, c; };
extern "C" {
extern char lbl_803D62B4[];
void fn_80298280(int);
void fn_8028E6C8(int, int);
void fn_8028D338(int);
void fn_802B1920(int, int);
int fn_80295FF8(P*, unsigned, S32*, int);
void fn_8029820C(int, int);
void fn_80297F04(S32*);
void fn_8028D378(int);
}
extern "C" void fn_8028E4C4(int idx, int arg, S32* cnt)
{
    Lst* l = (Lst*)(lbl_803D62B4 + 0x20 + idx * 16);
    if (l->head) {
        fn_80298280(0);
        fn_8028E6C8(idx, arg);
        fn_8028D338(idx);
        P* n = l->head;
        if (n) {
            do {
                P* p = n;
                while (p && (p->fl & 0x400))
                    p = p->next;
                if (!p)
                    break;
                D* d = p->d;
                n = p->next;
                unsigned f = d->f54;
                int sum = 0;
                int s18 = d->s18;
                unsigned key = f & 0x18c00;
                int base = *cnt;
                unsigned h = p->h;
                if (f & 0x400)
                    fn_802B1920(6, 1);
                else
                    fn_802B1920(6, 0);
                fn_802B1920(0x13, (key & 0x8000) ? 0x60 : 0);
                fn_802B1920(3, (key & 0x10000) ? 8 : 1);
                P* q = p;
                if (n != 0 || 1) {
                    do {
                        if (!(q->fl & 0x400) && q->h == h && q->d->s18 == s18 && (q->d->f54 & 0x18c00) == key) {
                            q->fl |= 0x400;
                            *(S32*)(lbl_803D62B4 + 0x604) = *(S32*)(lbl_803D62B4 + 0x604) + 1;
                            sum += fn_80295FF8(q, key, cnt, (q->d->f54 >> 21) & 1);
                        }
                        q = q->next;
                        if ((unsigned)(sum + base) > 199)
                            q = 0;
                    } while (q);
                }
                fn_80298280(h);
                fn_8029820C(base, sum * 4);
                if ((unsigned)(sum + base) > 199)
                    fn_80297F04(cnt);
            } while (n);
        }
        fn_8028D378(idx);
    }
}
