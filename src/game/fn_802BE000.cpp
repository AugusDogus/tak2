#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Chunk { GP(Chunk) prev; GP(Chunk) next; S32 arr[0x64]; S32 cnt; };
struct L { GP(Chunk) head; GP(Chunk) tail; S32 pad; S32 count; };
struct G { char pad[0x10]; L l; GP(Chunk) cur; };
extern "C" {
extern GP(G) lbl_8040586C;
void fn_801BADE8(void);
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
static inline void NewChunk(G* g)
{
    Chunk* c = new Chunk;
    c->cnt = 0;
    g->cur = c;
    fn_801BADE8();
    L* l = &g->l;
    Chunk* nc = g->cur;
    if (!l->head) {
        l->tail = nc;
        l->head = nc;
        nc->prev = 0;
        nc->next = 0;
    } else {
        nc->next = l->head;
        nc->prev = 0;
        l->head->prev = nc;
        l->head = nc;
    }
    l->count++;
}
struct UArr { GP(U16) data; S32 count, cap, grow, clr; };
extern "C" int fn_802BE000(char* o, int idx, U16* src, unsigned n)
{
    char* X = F(char*, o, 0x14);
    char* e = F(char*, X, 0) + idx * 8;
    int start = F(int, e, 0);
    unsigned cnt = F(unsigned, e, 4);
    if (!(n > cnt)) {
        for (unsigned i = 0; i < n; ) {
            F(unsigned short, F(char*, F(char*, o, 0x14), 0x18), (i + start) * 2) = src[i];
            i = (unsigned short)(i + 1);
        }
    } else {
        UArr* a = (UArr*)(X + 0x18);
        int oldCount = F(int, a, 4);
        int off = idx * 8;
        for (unsigned i = 0; i < n; i++) {
            int c = a->count;
            if (c == a->cap) {
                int oldSize = c * 2;
                int newSize = (c + a->grow) * 2;
                U16* nd = (U16*)new char[newSize];
                if (!nd)
                    continue;
                if (a->data) {
                    memcpy(nd, a->data, oldSize);
                    if (a->data)
                        delete a->data;
                }
                int ncap = a->cap + a->grow;
                int clr = a->clr;
                a->data = nd;
                a->cap = ncap;
                if (clr)
                    memset((char*)nd + oldSize, 0, newSize - oldSize);
            }
            U16* d = a->data;
            U16* at = d + c;
            int tail = a->count - c;
            if (tail)
                memmove(at + 1, at, tail * 2);
            d[c] = src[i];
            a->count++;
        }
        F(int, F(char*, F(char*, o, 0x14), 0), off) = oldCount;
        F(unsigned, F(char*, F(char*, o, 0x14), 0), off + 4) = n;
    }
    char* Y = F(char*, o, 0x14);
    int v = F(int, Y, 0x80);
    if (v) {
        G* g = lbl_8040586C;
        if (!g->cur)
            NewChunk(g);
        Chunk* c = g->cur;
        int ok;
        if (c->cnt > 99)
            ok = 0;
        else {
            c->arr[c->cnt] = v;
            ok = 1;
            c->cnt++;
        }
        if (!ok) {
            NewChunk(g);
            c = g->cur;
            if (c->cnt <= 99) {
                c->arr[c->cnt] = v;
                c->cnt++;
            }
        }
        F(int, Y, 0x80) = 0;
    }
    return idx;
}
