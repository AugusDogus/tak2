#include "port/types.h"
extern "C" { void* Heap_New(int); int DebugMenu__ctor(void*); }
extern "C" void fn_802DC360() { DebugMenu__ctor(Heap_New(0x4a4)); }
