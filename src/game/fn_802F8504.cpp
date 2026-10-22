#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* memset(void*, int, unsigned);
extern S32 lbl_804060F8;
extern char lbl_803E749C[], lbl_803E74A4[], lbl_803E748C[], lbl_803E7494[];
extern GP(char) lbl_804060E0;
extern GP(char) lbl_804060E4;
extern GP(F32) lbl_804060F0;
void fn_802EA61C(void*, int);
void fn_802C0BD8(void*, int);
}
struct PL { GP(GP(char)) data; S32 count, cap, grow, clear, f14; };
struct Mem { GP(PL) pl; S32 n; };
struct V18 { char pad[0x18]; virtual void D(int); };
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
static inline void Clear(Mem* m)
{
    if (m->n) {
        unsigned cnt = m->pl->count;
        for (unsigned k = 0; k < cnt;) {
            unsigned nk = k + 1;
            char* e = At(m->pl, k);
            if (e) {
                char* x = F(char*, e, 0x30);
                if (x) {
                    fn_802EA61C(x + 0xc, 2);
                    delete x;
                }
                delete e;
            }
            k = nk;
        }
    }
    PL* pl = m->pl;
    if (pl->clear) {
        if (pl->data)
            memset(pl->data, 0, pl->cap * 4);
    }
    pl->count = 0;
    pl = m->pl;
    if (pl->data)
        delete pl->data;
    pl->data = 0;
    pl->count = 0;
    pl->cap = 0;
}
extern "C" void fn_802F8504(void)
{
    if (lbl_804060F8) {
        lbl_804060F8 = 0;
        Clear((Mem*)lbl_803E749C);
        Clear((Mem*)lbl_803E74A4);
        Clear((Mem*)lbl_803E748C);
        Clear((Mem*)lbl_803E7494);
        V18* v = (V18*)lbl_804060E0;
        if (v)
            v->D(3);
        char* q = lbl_804060E4;
        lbl_804060E0 = 0;
        if (q)
            fn_802C0BD8(q, 3);
        F32* f = lbl_804060F0;
        lbl_804060E4 = 0;
        if (f)
            delete[] f;
        lbl_804060F0 = 0;
    }
}
