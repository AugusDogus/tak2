#include "port/types.h"
extern "C" { void* Heap_New(int); int EzNode__ctor(void*); }
extern "C" void fn_802DC2C4() { EzNode__ctor(Heap_New(0x14)); }
