#include "port/types.h"
struct TypeId { S32 val; S32 mask; };
struct Actor { S32 id; char pad4[0x30 - 4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void Wake(int); };
extern "C" {
extern TypeId lbl_803C5E7C[];
Actor* fn_800D3B3C(int);
void fn_802523D0(Actor*);
}
// Wake the linked actor if it is flagged; scripted ones also get their activation flag.
extern "C" void fn_8007A134(char* o)
{
    Actor* a = fn_800D3B3C(*(S32*)(o + 0x374));
    if (*(U16*)(*(GP(char)*)((char*)a + 0x80) + 2) & 1) {
        a->Wake(0);
        fn_802523D0(a);
        if ((a->id & lbl_803C5E7C[0].mask) == lbl_803C5E7C[0].val) *(S32*)((char*)a + 0x7b0) = 1;
    }
}
