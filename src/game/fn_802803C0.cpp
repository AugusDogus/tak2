#include "port/types.h"
extern "C" {
struct E { char d[0xb0]; };
int fn_8029AEA0(E* e, int a, int b);
struct A { S32 a; S32 count; S32 b; GP(E) items; };
void SecondaryModelSet__SetVisibilitySetByName(A* self, int x) {
    for (int i = 0; i < self->count; i++) fn_8029AEA0(&self->items[i], 0, x);
}
}
