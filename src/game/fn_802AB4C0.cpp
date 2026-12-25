// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
unsigned Hash__Buffer32(const char*, unsigned, unsigned);
int strlen(const char*);
typedef struct Ent { S32 hash; S32 pad[4]; } Ent;
typedef struct Tbl { char pad[20]; U32 count; char pad2[16]; GP(Ent) ents; } Tbl;
typedef struct Th { char pad[28]; GP(Tbl) vars; } Th;
}
extern "C" unsigned ts_FindVar(Th *self, const char *name) {
    int hash = Hash__Buffer32(name, strlen(name), 0);
    Tbl *t = self->vars;
    unsigned i;
    for (i = 0; i < t->count; i++) {
        if (hash == t->ents[i].hash) {
            return i;
        }
    }
    return -1;
}
