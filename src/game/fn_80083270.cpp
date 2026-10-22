#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent { GP(Ent) prev; GP(Ent) next; S32 pad8; Vec3f pos; char pad18[0xa4 - 0x18]; F32 size; char pada8[0xc8 - 0xa8];
    unsigned char kind; char padc9[0xd0 - 0xc9]; U32 flags; };
// Whether p is inside any active kind-1 entry's radius (owns its literals).
extern "C" int fn_80083270(char* o, Vec3f* p)
{
    for (Ent* c = F(Ent*, o, 0x1c); c; ) {
        Ent* e = c;
        c = c->next;
        if ((e->flags & 1) && e->kind == 1) {
            Vec3f d = e->pos - *p;
            float r = e->size * 0.1f;
            if (d.Length() < e->size * 0.25f + r) return 1;
        }
    }
    return 0;
}
