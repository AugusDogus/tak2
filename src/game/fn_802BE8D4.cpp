#include "port/types.h"
// Assertion trap stub: the original is a single invalid-opcode word (.long 1) then blr.
extern "C" void fn_802BE8D4(void)
{
    asm volatile(".long 1");
}
