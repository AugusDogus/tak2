#include "port/types.h"
extern "C" {
void fn_801BB9E0(void* p);
extern char lbl_8037AEA8[];
struct A { S32 a; GP(void) vt; };
void fn_801C6DB8(A* self, int flags) {
    self->vt = lbl_8037AEA8;
    if (flags & 1) fn_801BB9E0(self);
}
}
