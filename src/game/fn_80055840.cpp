#include "port/types.h"
extern "C" {
void Heap_Delete(void*);
}
extern "C" void fn_80055840(void* self, int flags) { if (flags & 1) Heap_Delete(self); }
