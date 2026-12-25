#include "port/types.h"
extern "C" { void* Heap_New(int); int GameMenu__ctor(void*); }
extern "C" void fn_802DC32C() { GameMenu__ctor(Heap_New(0x458)); }
