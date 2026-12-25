#include "port/types.h"
extern "C" {
void Heap_Delete(void* p);
int AvatarVoice__Stop(void* p);
extern char lbl_8037B858[];
struct A { char pad[0x18]; GP(void) vt; };
void fn_801C9E40(A* self, int flags) {
    self->vt = lbl_8037B858;
    AvatarVoice__Stop(self);
    if (flags & 1) Heap_Delete(self);
}
}
