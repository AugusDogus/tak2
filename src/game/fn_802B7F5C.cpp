#include "port/types.h"
struct TexSet { char pad[0x24]; S32 count; char pad28[4]; GP(U16) ids; char pad30[4]; S32 active; };
extern "C" void fn_802BF3FC(int, int);   // set texture flag
// Mark the set active and flag all its textures (0x20).
extern "C" void fn_802B7F5C(TexSet* s)
{
    s->active = 1;
    for (int i = 0; i < s->count; i++) fn_802BF3FC(s->ids[i], 0x20);
}
