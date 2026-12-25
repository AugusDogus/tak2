// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct Chunk { GP(Chunk) prev; GP(Chunk) next; GP(void) items[100]; S32 count; };
struct ChunkList { GP(Chunk) head; GP(Chunk) tail; S32 f8; S32 count; };
struct FreePool { char pad[0x10]; ChunkList chunks; GP(Chunk) current; };
struct Geometry { char pad[0x80]; GP(void) mesh; };
void* fn_801BB8D8(unsigned int);
void fn_801BADE8(void*);
extern GP(FreePool) lbl_8040586C;
}
static inline void AddHead(ChunkList* l, Chunk* c)
{
    if (l->head == 0) {
        l->tail = c;
        l->head = c;
        c->next = 0;
        c->prev = 0;
    } else {
        c->next = l->head;
        c->prev = 0;
        l->head->prev = c;
        l->head = c;
    }
    l->count++;
}
static inline Chunk* NewChunk() { Chunk* c = (Chunk*)fn_801BB8D8(sizeof(Chunk)); c->count = 0; return c; }
static inline void Grow(FreePool* p)
{
    p->current = NewChunk();
    fn_801BADE8(p->current);
    AddHead(&p->chunks, p->current);
}
static inline int Put(Chunk* c, void* item)
{
    if (c->count >= 100) return 0;
    c->items[c->count] = item;
    c->count++;
    return 1;
}
static inline void Free(FreePool* p, void* item)
{
    if (p->current == 0) Grow(p);
    if (!Put(p->current, item)) {
        Grow(p);
        Put(p->current, item);
    }
}
extern "C" void fn_802C1468(Geometry* g)
{
    if (g->mesh != 0) {
        Free(lbl_8040586C, g->mesh);
        g->mesh = 0;
    }
}
