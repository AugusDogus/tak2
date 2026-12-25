#include "port/types.h"
extern "C" {
void Heap_Delete(void*);
}
extern "C" void fn_802304BC(void* self, int flags) { if (flags & 1) Heap_Delete(self); }
