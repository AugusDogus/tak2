#include "port/types.h"
extern "C" void fn_801C0BA4(void*, char*, char*);
// Forward to fn_801C0BA4(x, this, this + 0x464).
extern "C" void fn_800785D0(char* o, void* x)
{
    fn_801C0BA4(x, o, o + 0x464);
}
