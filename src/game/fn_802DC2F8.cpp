#include "port/types.h"
extern "C" { void* Heap_New(int); int BaseMenu__Construct(void*); }
extern "C" void fn_802DC2F8() { BaseMenu__Construct(Heap_New(0xc0)); }
