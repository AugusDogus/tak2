#include "port/types.h"
struct TypeId { S32 val; S32 mask; };
extern "C" {
extern TypeId lbl_803C5D1C[];
extern char lbl_80353DBC[];
extern char lbl_80353DD0[];
void fn_801B77D8(char*, ...);
}
// Debug print "<msg> <name> - id" (or "<msg> - id") for an actor.
extern "C" void fn_80074810(void* o, char* msg, char* x)
{
    if ((*(S32*)x & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].val)
        fn_801B77D8(lbl_80353DBC, msg, x + 0x1b8, *(S32*)(x + 0x108));
    else
        fn_801B77D8(lbl_80353DD0, msg, *(S32*)(x + 0x108));
}
