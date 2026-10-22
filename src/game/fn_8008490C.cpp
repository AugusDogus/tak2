#include "port/types.h"
struct Obj { char pad[0x50]; virtual void Destroy(int); };
extern "C" void fn_801BAC74(void*);
// Destroy and free an entry.
extern "C" void fn_8008490C(void* o, Obj* x)
{
    if (x) {
        x->Destroy(2);
        fn_801BAC74(x);
    }
}
