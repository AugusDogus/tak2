// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* strncpy(char*, const char*, unsigned int);
extern char lbl_80382618[];
struct SoundList { S32 head, tail, owned, count; };
typedef struct SoundGroup {
    S32 id;
    char name[0x40];
    S32 f44;
    SoundList list;
    S32 f58, f5c, f60;
    GP(char) vt;
} SoundGroup;
}
static inline void Init(SoundList* l) { l->tail = 0; l->head = 0; l->owned = 1; l->count = 0; }
extern "C" SoundGroup* SoundGroup__Construct(SoundGroup* g, const char* name, int id, int d, int e)
{
    g->vt = lbl_80382618;
    g->id = id;
    g->f44 = e;
    Init(&g->list);
    strncpy(g->name, name, 63);
    g->name[63] = 0;
    g->f58 = d;
    g->f5c = 0;
    g->f60 = 0;
    return g;
}
