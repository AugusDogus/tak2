#include "port/types.h"
struct TypeId { S32 val; S32 mask; };
extern "C" {
extern TypeId kClass_Simple[];
extern char lbl_80353DBC[];
extern char lbl_80353DD0[];
void DebugPrintf(char*, ...);
}
// Debug print "<msg> <name> - id" (or "<msg> - id") for an actor.
extern "C" void fn_80074810(void* o, char* msg, char* x)
{
    if ((*(S32*)x & kClass_Simple[0].mask) == kClass_Simple[0].val)
        DebugPrintf(lbl_80353DBC, msg, x + 0x1b8, *(S32*)(x + 0x108));
    else
        DebugPrintf(lbl_80353DD0, msg, *(S32*)(x + 0x108));
}
