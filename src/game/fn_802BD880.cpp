// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void Heap_Delete(void*);
void ProcModel__QueueFreeGeometry(void*);
extern char lbl_803849F8[];
struct PtrArray { GP(void) data; S32 count, cap; };
struct Geometry { PtrArray a; char pad[0xc]; PtrArray b; };
struct ProcModel { char pad[0x14]; GP(Geometry) geometry; GP(char) vt; };
}
static inline void Destroy(PtrArray* a) { if (a->data) Heap_Delete(a->data); }
static inline void Clear(PtrArray* a) { Destroy(a); a->count = 0; a->cap = 0; a->data = 0; }
extern "C" void ProcModel__Destroy(ProcModel* m, int flags)
{
    Geometry* g = m->geometry;
    m->vt = lbl_803849F8;
    if (g) {
        Clear(&g->a);
        Clear(&g->b);
        ProcModel__QueueFreeGeometry(g);
        Destroy(&g->b);
        Destroy(&g->a);
        Heap_Delete(g);
    }
    if (flags & 1) Heap_Delete(m);
}
