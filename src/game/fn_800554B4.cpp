#include "port/types.h"
extern "C" {
void fn_801BB9E0(void*);
}
extern "C" void fn_800554B4(void* self, int flags) { if (flags & 1) fn_801BB9E0(self); }
