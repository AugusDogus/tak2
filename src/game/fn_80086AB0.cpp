#include "port/types.h"
extern "C" void fn_8008490C(char*, char*);
// Destroy the item in a slot and clear it.
extern "C" void fn_80086AB0(void* owner, GP(char)* slot)
{
    if (*slot) {
        fn_8008490C(*(GP(char)*)*slot, *slot);
        *slot = 0;
    }
}
