#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_801BA0CC(int n, int align);
void fn_801BADE8(void* p);
}
// Allocates (32-byte aligned) and registers the block; returns it.
extern "C" char* fn_802611C0(int n)
{
    char* p = fn_801BA0CC(n, 0x20);
    fn_801BADE8(p);
    return p;
}
