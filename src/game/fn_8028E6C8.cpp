#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Q { V3 p; F32 h; };
struct N { char pad[4]; U32 fl; char pad2[8]; V3 pos; char pad3[0x84 - 0x1c]; F32 add; char pad4[0x94 - 0x88]; F32 a, b; char pad5[0xa7 - 0x9c]; unsigned char c; char pad6[0xc4 - 0xa8]; GP(N) next; };
struct L { GP(N) head; S32 a, b, c; };
extern "C" {
extern char lbl_803D62B4[];
extern GP(char) lbl_803D6F44[];
extern Q lbl_803D616C;
extern const F32 lbl_80383AF4[];
int fn_8029596C(char*, char*, V3*);
char* fn_8029ACA4(void);
int fn_80271F4C(char*, Q*, int);
}
extern "C" void fn_8028E6C8(int idx, int bit)
{
    N* n = ((L*)(lbl_803D62B4 + 0x20))[idx].head;
    if (n) {
        unsigned m = 0x1000 << bit;
        GP(char)* tab = lbl_803D6F44;
        do {
            unsigned f = n->fl & ~0x400u;
            n->fl = f;
            if (f & 0xf000) {
                if (!(f & m)) {
                    n->fl = f | 0x400;
                    goto next;
                } else {
                    int p = (int)tab;
                    int end = p + 0x10;
                    do {
                        char* e = *(GP(char)*)p;
                        p += 4;
                        if (e) {
                            if (fn_8029596C(e + 0x40, e + 0x34, &n->pos)) {
                                n->fl |= 0x400;
                                break;
                            }
                        }
                    } while (p <= end);
                }
                if (n->fl & 0x400)
                    goto next;
            }
            {
                Q* q = &lbl_803D616C;
                q->p = n->pos;
                F32* mm = &n->a;
                float b = mm[1];
                float a = n->a;
                float v = b;
                if (!(a <= b))
                    v = a;
                q->h = v;
                q->h = v + n->add;
                if (fn_80271F4C(fn_8029ACA4() + 0x8c, q, 0))
                    n->fl |= 0x800;
                else
                    n->fl |= 0x400;
                float k = lbl_80383AF4[0];
                if (n->a == k || mm[1] == k || n->c == 0)
                    n->fl |= 0x400;
            }
        next:
            n = n->next;
        } while (n);
    }
}
