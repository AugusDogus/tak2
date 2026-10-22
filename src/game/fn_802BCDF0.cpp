#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802BBE14=1 PPC_FEWVALS=2
struct Big { char d[0xb18]; };
struct Ent { S32 w[28]; };
struct St { char pad[0x400]; GP(St) next; GP(St) prev; U32 hdr; Ent e[1]; };
struct Cache { GP(St) head; GP(St) tail; S32 pad; S32 count; char pad2[0x38 - 0x10]; S32 i38; };
extern "C" {
void fn_801BBAA8(int);
St* fn_802BBE14(Big*, int, int, int);
void fn_801BADE8(void);
void fn_801BB9E0(void*);
}
#define W(p, off) (*(S32*)((char*)(p) + (off)))
#define B(p, off) (*(unsigned char*)((char*)(p) + (off)))
static inline int Eq3(char* a, char* b)
{
    int r = 0;
    if (W(a, 0) == W(b, 0)) {
        if (W(a, 4) == W(b, 4)) r = (W(a, 8) ^ W(b, 8)) == 0;
    }
    return r;
}
static inline int Eq5(char* a, char* b)
{
    int r = 0;
    if (W(a, 0) == W(b, 0))
        if (W(a, 4) == W(b, 4))
            if (W(a, 8) == W(b, 8))
                if (B(a, 0xc) == B(b, 0xc)) r = (W(a, 0x10) ^ W(b, 0x10)) == 0;
    return r;
}
static inline int Eq4(char* a, char* b)
{
    int r = 0;
    if (W(a, 0) == W(b, 0))
        if (W(a, 4) == W(b, 4))
            if (W(a, 8) == W(b, 8)) r = (W(a, 0xc) ^ W(b, 0xc)) == 0;
    return r;
}
static inline int Eq2(char* a, char* b)
{
    int r = 0;
    if (W(a, 0) == W(b, 0)) r = (W(a, 4) ^ W(b, 4)) == 0;
    return r;
}
extern "C" St* fn_802BCDF0(Cache* c, int a, int b, int d)
{
    fn_801BBAA8(0x20);
    Big* mem = new Big;
    int f = 0;
    if (c->i38) f = d;
    St* n = fn_802BBE14(mem, a, b, f);
    fn_801BADE8();
    St* e = c->head;
    if (e) {
        unsigned key = n->hdr & ~0xffu;
        do {
            int same;
            if ((e->hdr & ~0xffu) != key) {
                same = 0;
            } else {
                int cnt = B(e, 0x408);
                int i = 0;
                if (i < cnt) {
                    char* pa = (char*)e + 0x40c;
                    char* pb = (char*)n + 0x40c;
                    do {
                        int ok = 0;
                        if (Eq3(pa, pb) && Eq5(pa + 0xc, pb + 0xc) && Eq4(pa + 0x20, pb + 0x20) && Eq5(pa + 0x30, pb + 0x30) &&
                            Eq4(pa + 0x44, pb + 0x44) && Eq5(pa + 0x54, pb + 0x54) && Eq2(pa + 0x68, pb + 0x68)) ok = 1;
                        if (!ok) goto notsame;
                        i++;
                        pa += 0x70;
                        pb += 0x70;
                    } while (i < cnt);
                }
                same = (W(e, 0xb10) ^ W(n, 0xb10)) == 0;
                goto test;
            notsame:
                same = 0;
            }
        test:
            if (same) {
                fn_801BB9E0(n);
                return e;
            }
            e = e->next;
        } while (e);
    }
    St* h = c->head;
    if (!h) {
        c->tail = n;
        c->head = n;
        n->prev = h;
        n->next = h;
    } else {
        n->next = h;
        n->prev = 0;
        c->head->prev = n;
        c->head = n;
    }
    c->count++;
    return n;
}
