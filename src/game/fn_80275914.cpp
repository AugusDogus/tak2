#include "port/types.h"
struct Loader { char pad[0x18]; GP(char) cur; S32 avail; };
extern "C" Loader lbl_803D6DE0;
// Consume n bytes in place.
extern "C" void fn_80275914(int n)
{
    Loader* l = &lbl_803D6DE0;
    l->cur += n;
    l->avail -= n;
}
