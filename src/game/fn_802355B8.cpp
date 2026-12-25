// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" void* fn_802378C0(void*);
struct List { S32 head, tail, count; };
static inline void Clear(List* l) { l->head = 0; l->tail = 0; l->count = 0; }
struct TerrainMeshPart {
    S32 f00, f04, f08, f0c;
    U8 flag;
    char pad[3];
    S32 f14, f18;
    List list;
    char bounds[8];
};
// Constructor: clears the fields and initialises the member at +0x28.
extern "C" TerrainMeshPart* TerrainMeshPart__Construct(TerrainMeshPart* p)
{
    Clear(&p->list);
    fn_802378C0(p->bounds);
    p->f00 = 0;
    p->f04 = 0;
    p->f08 = 0;
    p->flag = 0;
    p->f14 = 0;
    p->f18 = 0;
    return p;
}
