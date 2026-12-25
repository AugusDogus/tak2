// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { S32 id; char pad[16]; } VarEntry;
typedef struct { char pad[20]; S32 count; char pad2[16]; GP(VarEntry) vars; } VarList;
typedef struct { char pad[28]; GP(VarList) list; char pad2[8]; GP(F32) floats; } Slot;
typedef struct { char pad[240]; GP(Slot) slots[1]; } AnimState;

int AnimScript__CopyVariablesByName(AnimState *dst, int di, AnimState *src, int si) {
    Slot *d = dst->slots[di];
    unsigned int i = 0;
    Slot *s = src->slots[si];

    while (i < (unsigned int)d->list->count) {
        unsigned int j = 0;
        while (j < (unsigned int)s->list->count) {
            if (s->list->vars[j].id == d->list->vars[i].id) {
                d->floats[i] = s->floats[j];
                break;
            }
            j++;
        }
        i++;
    }
}
}
