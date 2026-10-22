#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
struct HN { GP(char) node; GP(HN) prev; GP(HN) next; S32 stamp; S32 pos; };
struct Obj { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS1(e) virtual void Q33(void* p, void* r); };
extern "C" {
extern GP(char) lbl_80405750;
void fn_80181434(void*, void*);
char* fn_802538AC(void* a, void* c, void* b, void* p);
}
static inline void RelH(HN* H)
{
    if (H->node) {
        char* n = H->node;
        char* S2 = F(char*, n, 0);
        if (H == F(HN*, S2, 0x30))
            F(HN*, S2, 0x30) = H->prev;
        H->prev->next = H->next;
        if (H->next)
            H->next->prev = H->prev;
        ((N*)H->node)->D(2);
        n = H->node;
        L* l = (L*)S2;
        if (F(int, n, 0xc) == l->head) {
            l->tail = F(int, n, 4);
            int p = F(int, n, 4);
            if (p == -1)
                l->head = 0;
            else {
                char* t = l->base + p;
                int h = F(int, t, 0xc);
                l->head = h;
                F(int, t, 8) = h;
            }
        } else {
            char* t = l->base + F(int, n, 8);
            F(int, t, 4) = F(int, n, 4);
            if (F(int, n, 4) != -1)
                F(int, l->base + F(int, n, 4), 8) = F(int, n, 8);
        }
        H->stamp = 0;
        H->pos = -1;
        H->node = 0;
        H->prev = 0;
        H->next = 0;
    }
}
extern "C" void fn_80253468(void* a, Obj* b, void* c)
{
    HN H;
    H.node = 0;
    H.pos = -1;
    H.prev = 0;
    H.next = 0;
    H.stamp = 0;
    char* G = lbl_80405750;
    char* S = G + 4;
    RelH(&H);
    int pos = F(int, S, 0xc);
    char* nd;
    if ((unsigned)(pos + 0x14) < F(unsigned, S, 0x14)) {
        nd = F(char*, S, 0) + pos;
        F(int, nd, 4) = F(int, S, 0x10);
        F(int, S, 0x10) = F(int, S, 0xc);
        F(int, S, 0xc) = pos + 0x14;
        F(int, nd, 8) = pos + 0x14;
        F(int, nd, 0xc) = F(int, S, 0xc);
    } else
        nd = 0;
    if (nd) {
        fn_80181434(nd, S);
        H.node = nd;
        H.next = 0;
        H.prev = F(HN*, S, 0x30);
        H.stamp = F(int, S, 0xc);
        H.pos = pos;
        F(HN*, S, 0x30)->next = &H;
        F(HN*, S, 0x30) = &H;
    }
    char* r = fn_802538AC(a, c, b, lbl_80405750 + 0x38);
    if (r)
        b->Q33(lbl_80405750 + 0x38, r);
    r = fn_802538AC(a, c, b, lbl_80405750 + 0x1088);
    if (r)
        b->Q33(lbl_80405750 + 0x1088, r);
    RelH(&H);
    RelH(&H);
}
