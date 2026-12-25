#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* Heap_New(unsigned n);   // operator new
char* fn_8025DF84(void* mem, int a);
}
// Allocates and constructs the 0x28-byte object.
extern "C" char* fn_8025F7E4(int unused, int a)
{
    return fn_8025DF84(Heap_New(0x28), a);
}
