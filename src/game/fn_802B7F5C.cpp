#include "port/types.h"
struct TexSet { char pad[0x24]; S32 count; char pad28[4]; GP(U16) ids; char pad30[4]; S32 active; };
extern "C" void TexBind__AddFlags(int, int);   // set texture flag
// Mark the set active and flag all its textures (0x20).
extern "C" void TextureSet__SetPersistent(TexSet* s)
{
    s->active = 1;
    for (int i = 0; i < s->count; i++) TexBind__AddFlags(s->ids[i], 0x20);
}
