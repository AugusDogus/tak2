#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent { GP(Ent) prev; GP(Ent) next; S32 pad8; Vec3f pos; char pad18[0xac - 0x18]; F32 stamp; char padb0[0xc8 - 0xb0];
    unsigned char kind; };
struct Msg { S32 type; S32 kind; Vec3f pos; F32 r1, r2; };
extern "C" void fn_80082594(Ent*, float);
// Blast message 0xb0015: puff every idle kind-0 entry inside the blast radius (owns its literals).
extern "C" void fn_80083BE0(char* o, int msg, Msg* m)
{
    if (msg != 0xb0015) return;
    float r2 = m->r2 * m->r2;
    for (Ent* e = F(Ent*, o, 0x1c); e; e = e->next) {
        int hit = e->kind == 0;
        if (e->stamp > 0.0f) hit = 0;
        else {
            Vec3f d = m->pos - e->pos;
            if (!((d * d).Ref().Sum() <= r2)) hit = 0;
        }
        if (hit) fn_80082594(e, 0.25f);
    }
}
