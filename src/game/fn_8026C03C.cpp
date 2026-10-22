#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern GP(char) lbl_80406000; }
struct Ob { char d[0x98]; virtual void Free(int flags); };   // vptr at +0x98, slot 0
// Destroys the global registry.
extern "C" void fn_8026C03C(void)
{
    Ob* g = (Ob*)lbl_80406000;
    if (g) g->Free(3);
    lbl_80406000 = 0;
}
