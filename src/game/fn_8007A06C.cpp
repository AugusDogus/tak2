#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
struct Actor { S32 id; char pad4[0x30 - 4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual unsigned Flags(char*); };
extern "C" {
extern TypeId kClass_Protagonist[];
extern U32 lbl_80407070;
extern S32 lbl_80407084;
int fn_801B10B8(char*, Actor*, void*, void*);
}
// Collision filter: with no bounce, ignore non-actors and actors flagged lbl_80407070 (owns its literal).
extern "C" int fn_8007A06C(char* o, Actor* x, void* a, void* b)
{
    if (F(float, F(char*, o, 0x36c), 4) == 0.0f) {
        if ((x->id & kClass_Protagonist[0].mask) != kClass_Protagonist[0].val || (x->Flags(o) & lbl_80407070)) return lbl_80407084;
    }
    return fn_801B10B8(o, x, a, b);
}
