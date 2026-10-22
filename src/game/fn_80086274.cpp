#include "port/types.h"
struct Inv { GP(char) owner; GP(char) items[0x6a]; S32 cur; };
extern "C" void fn_80086AB0(char*, GP(char)*);
// Destructor: release every slot, free when asked.
extern "C" void fn_80086274(Inv* v, int flags)
{
    for (unsigned i = 0; i <= 0x69; i++) fn_80086AB0(v->owner, &v->items[i]);
    if (flags & 1) delete (char*)v;
}
