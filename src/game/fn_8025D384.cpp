#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct N { char pad[0x34]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
extern "C" { void* fn_8025D7B4(void*, void*); void* Heap_New(int); N* SfxEnvPlayer__Construct(void*, void*, void*, void*); }
extern "C" N* Audio__CreateSfxEnvPlayer(char* t, void* b, void* c) {
    if (!F(void*, t, 0x180)) return 0;
    void* r = fn_8025D7B4(t, c);
    if (!r) return 0;
    N* n = SfxEnvPlayer__Construct(Heap_New(0x20c), b, F(void*, t, 0x180), r);
    if (!n) return 0;
    L* l = &F(L, t, 0x1c8);
    if (!l->head) {
        l->tail = n;
        l->head = n;
        n->next = 0;
        n->prev = 0;
    } else {
        n->next = 0;
        n->prev = l->tail;
        l->tail->next = n;
        l->tail = n;
    }
    l->count++;
    return n;
}
