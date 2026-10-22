#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Itm { char pad[0x34]; virtual void Del(int); VS4(a) virtual int Has(const char*); };
extern "C" {
char* fn_80191044(void*, const void*, int);
Itm* fn_8023A170(void*);
int fn_8023A238(Itm*, void*, char*);
int fn_80249E30(Itm*, Itm*);
char* fn_80239820(void*);
void fn_80239838(void*, int);
int fn_8023A764(Itm*);
void fn_80239BA8(void*, void*, unsigned);
}
extern "C" char* fn_802398C0(char* o)
{
    char* lst = 0;
    char* h = F(char*, o, 0xc);
    if (!h)
        return 0;
    char* t = F(char*, h, 4);
    if (!t)
        return 0;
    int have = lst != 0;
    for (int i = 0; i < F(unsigned short, h, 0); i++, t += 0xf0) {
        for (int j = 0; j <= 15; j++) {
            if (F(unsigned char, t + 0xb0, j) != 0x21)
                continue;
            char buf[0x20];
            fn_80191044(buf, t + 0xb0, j);
            buf[j] = 0;
            if (have) {
                Itm* hd = F(Itm*, lst, 0);
                if (hd->Has(buf))
                    break;
            }
            Itm* n = fn_8023A170(operator new(0x18c));
            if (!n || !fn_8023A238(n, o, buf)) {
                if (n)
                    n->Del(3);
                if (!have)
                    return 0;
                fn_80239838(lst, 3);
                return 0;
            }
            Itm* f = 0;
            if (have) {
                for (f = F(Itm*, lst, 0); f; f = F(Itm*, f, 0x17c))
                    if (fn_80249E30(f, n))
                        break;
            }
            if (f)
                break;
            if (!have) {
                lst = fn_80239820(operator new(0xc));
                if (!lst) {
                    if (n)
                        n->Del(3);
                    return 0;
                }
                F(Itm*, lst, 0) = n;
                have = 1;
                F(int, n, 0x17c) = 0;
            } else {
                unsigned k = fn_8023A764(n);
                if (k < (unsigned)fn_8023A764(F(Itm*, lst, 0))) {
                    F(Itm*, n, 0x17c) = F(Itm*, lst, 0);
                    F(Itm*, lst, 0) = n;
                } else {
                    Itm* p = F(Itm*, lst, 0);
                    Itm* q;
                    for (;;) {
                        q = F(Itm*, p, 0x17c);
                        if (q && k >= (unsigned)fn_8023A764(q))
                            p = q;
                        else
                            break;
                    }
                    F(Itm*, n, 0x17c) = q;
                    F(Itm*, p, 0x17c) = n;
                }
            }
            break;
        }
    }
    if (have) {
        unsigned mask = 0;
        for (Itm* p = F(Itm*, lst, 0); p; p = F(Itm*, p, 0x17c)) {
            for (Itm* q = F(Itm*, p, 0); q; q = F(Itm*, q, 0))
                F(Itm*, q, 0x17c) = F(Itm*, p, 0x17c);
            mask |= 1 << fn_8023A764(p);
        }
        fn_80239BA8(lst, o, mask);
    }
    return lst;
}
