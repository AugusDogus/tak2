#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent { GP(Ent) prev; GP(Ent) next; S32 pad8; Vec3f pos; char pad18[0x30 - 0x18]; char rot[0xa4 - 0x30]; F32 size;
    char pada8[0xc8 - 0xa8]; unsigned char kind; char padc9[0xd0 - 0xc9]; U32 flags; };
extern "C" {
extern GP(char) lbl_80404FA0[2];
extern char lbl_80354D58[];
extern F32 lbl_80406F68;
void fn_800826A8(Ent*, float);
int ParticleEffect_Spawn(char*, Vec3f*, char*, int, int, float, float, int, float, float, int, int, int, int);
int Sfx_Play3DAtPos(char*, Vec3f*, int);
}
// Something stepped at p: every active entry within 0.2 of its size pulses, splashes and sloshes (owns its literals).
extern "C" void fn_80083114(char* o, Vec3f* p)
{
    for (Ent* c = F(Ent*, o, 0x1c); c; ) {
        Ent* e = c;
        c = c->next;
        if (e->flags & 1) {
            Vec3f d = e->pos - *p;
            float r = e->size * 0.2f;
            if (!((d * d).Ref().Sum() >= r * r)) {
                fn_800826A8(e, -lbl_80406F68);
                GP(char)* tbl = lbl_80404FA0;
                ParticleEffect_Spawn(tbl[e->kind], &e->pos, e->rot, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                Sfx_Play3DAtPos(lbl_80354D58, &e->pos, 0);
            }
        }
    }
}
