#include "port/types.h"
extern "C" {
void fn_801BB9E0(void*);
}
extern "C" void fn_80277718(void* self, int flags) { if (flags & 1) fn_801BB9E0(self); }
