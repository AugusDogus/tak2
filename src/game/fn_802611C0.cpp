#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* MemAlloc(int n, int align);
void MemDebugStub(void* p);
}
// Allocates (32-byte aligned) and registers the block; returns it.
extern "C" char* fn_802611C0(int n)
{
    char* p = MemAlloc(n, 0x20);
    MemDebugStub(p);
    return p;
}
