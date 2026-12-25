#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* Heap_New(unsigned n);   // operator new
char* fn_8025E354(void* mem, int a);
}
// Allocates and constructs the 0x10-byte object.
extern "C" char* fn_8025FC6C(int a)
{
    return fn_8025E354(Heap_New(0x10), a);
}
