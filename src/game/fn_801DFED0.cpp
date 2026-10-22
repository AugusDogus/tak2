#include "port/types.h"
extern "C" {
int fn_802AB650(void*, int);
struct B { char pad[0x370]; S32 v; };
struct A { char pad[0xc8]; GP(B) b; };
void fn_801DFED0(A* self, int ch) {
    self->b->v = fn_802AB650(self, ch);
}
}
