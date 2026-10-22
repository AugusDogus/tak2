#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=2
#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* memset(void*, int, unsigned);
extern const F32 lbl_80381870[];
void fn_802602B8(void*, float);
void fn_80260484(void*);
int fn_80264B90(void*);
int fn_80264BA4(void*);
void fn_80264B0C(void*);
void fn_8025DA3C(void*, void*);
void fn_8026A5A0(void);
}
struct PL { GP(GP(char)) data; S32 count, cap, grow, clear, f14; };
struct V3C { char pad[0x3c]; VS4(a) virtual void D(int); };
struct V64 { char pad[0x64]; VS3(a) virtual void D(int); };
struct V60A { char pad[0x60]; VS8(a) VS8(b) virtual void Q(); };
struct VF8 { char pad[0x60]; VS8(a) VS8(b) VS8(c) VS6(d) virtual void Q(float f, int a); };
struct V50 { char pad[0x60]; VS8(a) VS1(b) virtual void Q(); };
static inline char* At(PL* pl, int k)
{
    int n = pl->count;
    if (k < 0) {
        do {
            k += n;
        } while (k < 0);
    }
    if (k >= n) {
        do {
            k -= n;
        } while (k >= n);
    }
    return pl->data[k];
}
static inline void Unlink(char* o, char* n)
{
    if (F(GP(char), o, 0x1c8) == n)
        F(GP(char), o, 0x1c8) = F(GP(char), n, 0x38);
    else
        F(GP(char), F(GP(char), n, 0x34), 0x38) = F(GP(char), n, 0x38);
    if (F(GP(char), o, 0x1cc) == n)
        F(GP(char), o, 0x1cc) = F(GP(char), n, 0x34);
    else
        F(GP(char), F(GP(char), n, 0x38), 0x34) = F(GP(char), n, 0x34);
    if (F(S32, o, 0x1d0)) {
        if (n)
            ((V3C*)n)->D(3);
    } else {
        F(S32, n, 0x38) = 0;
        F(S32, n, 0x34) = 0;
    }
    F(S32, o, 0x1d4) = F(S32, o, 0x1d4) - 1;
}
extern "C" void fn_8025B694(char* o, int flag)
{
    float f = lbl_80381870[0];
    fn_802602B8(o, f);
    fn_80260484(o);
    char* sub = o + 0xcc;
    fn_802602B8(sub, f);
    fn_80260484(sub);
    char* n = F(GP(char), o, 0x1c8);
    while (n) {
        char* nx = F(GP(char), n, 0x38);
        if (fn_80264B90(n) || fn_80264BA4(n))
            Unlink(o, n);
        else
            fn_80264B0C(n);
        n = nx;
    }
    if (flag == 0) {
        char* h = F(GP(char), o, 0x1c8);
        while (h) {
            Unlink(o, h);
            h = F(GP(char), o, 0x1c8);
        }
        PL* pl = F(GP(PL), o, 0x190);
        for (int i = 0; i < pl->count;) {
            char* e = At(pl, i);
            i++;
            if (e) {
                F(GP(char), e, 0) = F(GP(char), o, 0x1b8);
                F(GP(char), o, 0x1b8) = e;
            }
            pl = F(GP(PL), o, 0x190);
        }
        if (F(S32, o, 0x194)) {
            unsigned cnt = pl->count;
            for (unsigned k = 0; k < cnt;) {
                unsigned nk = k + 1;
                char* e = At(F(GP(PL), o, 0x190), k);
                if (e)
                    delete e;
                k = nk;
            }
        }
        PL* p2 = F(GP(PL), o, 0x190);
        if (p2->clear) {
            if (p2->data)
                memset(p2->data, 0, p2->cap * 4);
        }
        p2->count = 0;
        for (int i = 0; i < F(GP(PL), o, 0x188)->count;) {
            PL* q = F(GP(PL), o, 0x188);
            char* e = At(q, i);
            i++;
            fn_8025DA3C(o, e);
        }
        if (F(S32, o, 0x18c)) {
            unsigned cnt = F(GP(PL), o, 0x188)->count;
            for (unsigned k = 0; k < cnt;) {
                unsigned nk = k + 1;
                char* e = At(F(GP(PL), o, 0x188), k);
                if (e)
                    ((V64*)e)->D(3);
                k = nk;
            }
        }
        PL* p3 = F(GP(PL), o, 0x188);
        if (p3->clear) {
            if (p3->data)
                memset(p3->data, 0, p3->cap * 4);
        }
        p3->count = 0;
        char* q = F(GP(char), o, 0x180);
        if (q)
            ((V60A*)q)->Q();
        fn_8026A5A0();
    }
    char* r = F(GP(char), o, 0x180);
    if (r) {
        ((VF8*)r)->Q(lbl_80381870[0], 1);
        char* r2 = F(GP(char), o, 0x180);
        if (r2)
            ((V50*)r2)->Q();
    }
}
