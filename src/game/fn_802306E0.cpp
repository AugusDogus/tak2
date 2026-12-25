// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct Ent { S32 mask; GP(char) node; } Ent;
typedef struct Qt { S32 root; Ent ents[32]; S32 count; } Qt;
void fn_80230E14(char *);
Qt *TerrainQuadtree__Construct(Qt *self, int root, S32 *sizes, char *data) {
    int i; S32 *s; char *d;
    self->root = root; self->count = 0;
    d = data; s = sizes; i = 0;
    do {
        if (s[1] != 0) {
            self->ents[self->count].node = d; self->ents[self->count].mask = 1 << i;
            fn_80230E14(self->ents[self->count].node);
            d += s[1]; self->count++;
        }
        i++; s++;
    } while (i <= 31);
    return self; }
}
