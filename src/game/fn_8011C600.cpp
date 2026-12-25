#include "port/types.h"
#include "game/vtab.h"
struct Type { char pad[0x1c]; S32 id; };
struct Obj { char pad[0x30]; VS8(a) VS3(b) virtual void Drop(int); };
extern "C" void CSimple_UpdateCollisionMask(Obj*);
struct Held : Obj { char pad34[0x5a8]; GP(Type) type; S32 m5e0; char pad5e4[0x1c]; S32 flags; void Release() { m5e0 = 1; CSimple_UpdateCollisionMask(this); } };
struct Rec { U32 flags; char pad[0xcc]; };
struct Inv { char pad[0x1a4]; GP(Rec) recs; char pad1a8[8]; S32 cur; bool Is(int i, U32 f) { return (recs[i].flags & f) == f; } };
struct Player { char pad[0x5bf8]; GP(Inv) inv; char pad5bfc[0x8dc]; GP(Held) held; };
struct C { char pad[0x21c]; GP(Player) o; };
extern "C" void fn_8009B680(Held*);
extern "C" int fn_8011C064(C*, int, int, int);
extern "C" void CActor_MarkForDeath(Held*, float);
extern "C" void fn_8011C600(C* p) { fn_8009B680(p->o->held); p->o->held->Release(); fn_8011C064(p, p->o->held->type->id, p->o->held->flags, 0); if (!(p->o->inv->Is(p->o->inv->cur, 4))) { CActor_MarkForDeath(p->o->held, 0.0f); p->o->held = 0; } else p->o->held->Drop(1); }
