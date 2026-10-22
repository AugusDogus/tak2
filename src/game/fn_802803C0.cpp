#include "port/types.h"
extern "C" {
struct E { char d[0xb0]; };
void fn_8029AEA0(E* e, int a, int b);
struct A { S32 a; S32 count; S32 b; GP(E) items; };
void fn_802803C0(A* self, int x) {
    for (int i = 0; i < self->count; i++) fn_8029AEA0(&self->items[i], 0, x);
}
}
