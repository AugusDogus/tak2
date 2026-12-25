// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* fn_802B7EE4(void);
void fn_801BBC00(void*, void*);
unsigned short fn_802B7F44(void*, int);
void fn_802B7874(void*, void*);
int fn_802BF3FC(unsigned short, int);
struct Texture { char pad[0x48]; };
struct TextureSet { char pad[8]; S32 f8, count; union { S32 name; U16 id; } u; char pad2[4]; Texture textures[1]; };
struct Resource { U16 f0, flags; S32 size; };
}
extern "C" int fn_802B7E10(TextureSet* set, Resource* res, GP(TextureSet)* outSet, S32* outSize)
{
    fn_801BBC00(fn_802B7EE4() + 0x38, set);
    Texture* t = set->textures;
    for (int i = 0; i < set->count; i++, t++)
        fn_802B7874(t, set);
    set->u.id = fn_802B7F44(fn_802B7EE4(), set->u.name);
    fn_802BF3FC(set->u.id, 16);
    set->f8 = 0xffff;
    res->flags &= ~1;
    *outSet = set;
    *outSize = res->size;
    return 1;
}
