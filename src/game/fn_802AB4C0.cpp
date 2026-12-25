// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
unsigned fn_801BFEA8(const char*, unsigned, unsigned);
int fn_80190E70(const char*);
typedef struct Ent { S32 hash; S32 pad[4]; } Ent;
typedef struct Tbl { char pad[20]; U32 count; char pad2[16]; GP(Ent) ents; } Tbl;
typedef struct Th { char pad[28]; GP(Tbl) vars; } Th;
}
extern "C" unsigned fn_802AB4C0(Th *self, const char *name) {
    int hash = fn_801BFEA8(name, fn_80190E70(name), 0);
    Tbl *t = self->vars;
    unsigned i;
    for (i = 0; i < t->count; i++) {
        if (hash == t->ents[i].hash) {
            return i;
        }
    }
    return -1;
}
