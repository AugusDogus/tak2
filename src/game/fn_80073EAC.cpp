#include "port/types.h"
struct TypeId { S32 val; S32 mask; S32 excl; };
struct TypeId2 { S32 val; S32 mask; };
extern "C" {
extern TypeId kClass_Simple[];
extern TypeId kClass_Floater[];
extern TypeId lbl_803C5D3C[];
extern TypeId kClass_Mover[];
extern TypeId lbl_803C5D6C[];
extern TypeId kClass_Catapult[];
extern TypeId lbl_803C5DAC[];
extern TypeId lbl_803C5DCC[];
extern TypeId lbl_803C5DEC[];
extern TypeId lbl_803C5DFC[];
extern TypeId lbl_803C5E0C[];
extern TypeId lbl_803C5E1C[];
extern TypeId kClass_Fighter[];
extern TypeId lbl_803C5E7C[];
extern TypeId kClass_Enemy[];
extern TypeId lbl_803C5E9C[];
extern TypeId2 kClass_Pickup[];
extern TypeId2 kClass_Avatar[];
extern TypeId2 kClass_Missile[];
}
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; };
extern "C" Globals* gWorld;
static inline int IsA(int id, TypeId* t)
{
    int r = 0;
    if ((id & t->mask) == t->val) r = (id & t->excl) == 0;
    return r;
}
static inline int IsS(int id, TypeId2* t)
{
    return (id & t->mask) == t->val;
}
// The last group: the caller gives the same kind either way.
static inline int IsKind5(int id)
{
    if (IsA(id, lbl_803C5DEC)) return 1;
    if (IsA(id, lbl_803C5DCC)) return 1;
    if (IsA(id, lbl_803C5E9C)) return 1;
    if (IsA(id, lbl_803C5D3C)) return 1;
    if (IsA(id, lbl_803C5D6C)) return 1;
    if (IsA(id, lbl_803C5DAC)) return 1;
    return 0;
}
// Actor kind from its type id: 0 pickup, 1 respawner, 2 ..., 4 world-15 special, 3/5 groups of scripted types.
extern "C" int fn_80073EAC(S32* x)
{
    if (IsS(*x, kClass_Pickup)) return 0;
    if (IsS(*x, kClass_Avatar)) return 1;
    if (IsS(*x, kClass_Missile)) return 2;
    if (IsA(*x, kClass_Catapult) && gWorld->info->world == 15) return 4;

    if (IsA(*x, kClass_Simple) ||
        IsA(*x, kClass_Floater) ||
        IsA(*x, lbl_803C5DFC) ||
        IsA(*x, kClass_Mover) ||
        IsA(*x, kClass_Fighter) ||
        IsA(*x, lbl_803C5E0C) ||
        IsA(*x, lbl_803C5E7C) ||
        IsA(*x, lbl_803C5E1C) ||
        IsA(*x, kClass_Enemy) ||
        IsA(*x, lbl_803C5E9C)) return 3;
    int kind = 5;
    if (IsKind5(*x)) kind = 5;
    return kind;
}
