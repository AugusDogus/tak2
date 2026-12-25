// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void* fn_80264054(void*, int, int, int);
int fn_80264CB8(void*);
void SfxEnvPlayer__InitSourceLists(void*, void*);
extern char lbl_80382290[];
struct SfxList { S32 head, tail, owned, count; };
struct EnvSlot { char pad[0x1c]; };
typedef struct SfxEnvPlayer {
    char pad[0x3c];
    GP(char) vt;
    char pad2[0xac - 0x40];
    S32 enabled, zones, b4, b8, bc, c0;
    F32 c4;
    S32 c8;
    F32 cc;
    char emitter[0x17c - 0xd0];
    S32 f17c, f180;
    EnvSlot slots[4];
    SfxList list;
    S32 f204, f208;
} SfxEnvPlayer;
}
static inline void Init(SfxList* l) { l->tail = 0; l->head = 0; l->owned = 1; l->count = 0; }
extern "C" SfxEnvPlayer* SfxEnvPlayer__Construct(SfxEnvPlayer* p, int a, int b, int c)
{
    fn_80264054(p, a, b, c);
    p->vt = lbl_80382290;
    fn_80264CB8(p->emitter);
    Init(&p->list);
    p->zones = 0;
    p->b8 = 0;
    p->bc = 0;
    p->b4 = 0;
    p->c0 = 0;
    p->c8 = 0;
    p->c4 = 1.0f;
    p->f17c = 0;
    p->cc = 1.0f;
    p->f180 = 0;
    for (int i = 0; i < 4; i++)
        SfxEnvPlayer__InitSourceLists(p, &p->slots[i]);
    p->f204 = 0;
    p->f208 = 0;
    p->enabled = 1;
    return p;
}
