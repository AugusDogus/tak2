#include "port/types.h"
extern "C" {
void Heap_Delete(void*);
}
extern "C" void fn_802F1B64(void* self, int flags) { if (flags & 1) Heap_Delete(self); }
