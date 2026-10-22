#include "port/types.h"
struct Chunk { GP(Chunk) prev; GP(Chunk) next; S32 arr[0x64]; S32 cnt; };
struct L { GP(Chunk) head; GP(Chunk) tail; S32 pad; S32 count; };
struct G { char pad[0x10]; L l; GP(Chunk) cur; };
extern "C" {
extern GP(G) lbl_8040586C;
void fn_801BADE8(void);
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
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ar { GP(void) p; S32 a, b; };
extern "C" void fn_802BDE44(char* o)
{
    char* d = F(char*, o, 0x14);
    if (F(void*, d, 0)) delete F(char*, d, 0);
    int z = 0;
    F(int, d, 0) = z;
    F(int, d, 4) = z;
    F(int, d, 8) = z;
    d = F(char*, o, 0x14);
    char* p18 = d + 0x18;
    if (F(void*, d, 0x18)) delete F(char*, d, 0x18);
    F(int, p18, 8) = z;
    F(int, p18, 4) = z;
    F(int, d, 0x18) = z;
    d = F(char*, o, 0x14);
    int x = F(int, d, 0x80);
    if (x) {
        G* g = lbl_8040586C;
        if (!g->cur)
            NewChunk(g);
        int ok;
        Chunk* c = g->cur;
        if (c->cnt > 99) {
            ok = 0;
        } else {
            c->arr[c->cnt] = x;
            ok = 1;
            c->cnt++;
        }
        if (!ok) {
            NewChunk(g);
            c = g->cur;
            if (c->cnt <= 99) {
                c->arr[c->cnt] = x;
                c->cnt++;
            }
        }
        F(int, d, 0x80) = 0;
    }
}
