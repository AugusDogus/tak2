#include "port/types.h"
extern "C" {
int ts_PopInt(void*, int);
struct B { char pad[0x370]; S32 v; };
struct A { char pad[0xc8]; GP(B) b; };
void RegisterEventEntryPoint(A* self, int ch) {
    self->b->v = ts_PopInt(self, ch);
}
}
