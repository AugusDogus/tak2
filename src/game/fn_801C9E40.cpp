#include "port/types.h"
extern "C" {
void fn_801BB9E0(void* p);
void fn_801CA098(void* p);
extern char lbl_8037B858[];
struct A { char pad[0x18]; GP(void) vt; };
void fn_801C9E40(A* self, int flags) {
    self->vt = lbl_8037B858;
    fn_801CA098(self);
    if (flags & 1) fn_801BB9E0(self);
}
}
