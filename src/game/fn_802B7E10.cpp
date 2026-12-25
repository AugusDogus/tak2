// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* fn_802B7EE4(void);
void SList__PushFront(void*, void*);
unsigned short fn_802B7F44(void*, int);
void TextureSet__RelocatePointers(void*, void*);
int TexBind__AddFlags(unsigned short, int);
struct Texture { char pad[0x48]; };
struct TextureSet { char pad[8]; S32 f8, count; union { S32 name; U16 id; } u; char pad2[4]; Texture textures[1]; };
struct Resource { U16 f0, flags; S32 size; };
}
extern "C" int TextureMgr__RegisterTextureSet(TextureSet* set, Resource* res, GP(TextureSet)* outSet, S32* outSize)
{
    SList__PushFront(fn_802B7EE4() + 0x38, set);
    Texture* t = set->textures;
    for (int i = 0; i < set->count; i++, t++)
        TextureSet__RelocatePointers(t, set);
    set->u.id = fn_802B7F44(fn_802B7EE4(), set->u.name);
    TexBind__AddFlags(set->u.id, 16);
    set->f8 = 0xffff;
    res->flags &= ~1;
    *outSet = set;
    *outSize = res->size;
    return 1;
}
