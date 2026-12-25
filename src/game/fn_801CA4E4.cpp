#include "port/types.h"
extern "C" {
void Heap_Delete(void*);
}
extern "C" void fn_801CA4E4(void* self, int flags) { if (flags & 1) Heap_Delete(self); }
