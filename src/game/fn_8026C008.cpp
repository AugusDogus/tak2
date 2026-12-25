#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) gPathMgr;
void* Heap_New(unsigned n);   // operator new
char* fn_8026BEE0(void* o);
}
// Creates the global registry.
extern "C" void fn_8026C008(void)
{
    gPathMgr = fn_8026BEE0(Heap_New(0x9c));
}
