// Player pickup sweep: collects every pickup kind within `range` (doubled while p+0x650c is set); kind 0x16 at two
// thirds of the range except in levels 2, 8 and 0x15, and kind 8 within 1 unit while the power mode (p+0x5bf8 ->
// +0x1b0) is 0 or 5. The original also ors the results together and never uses the sum.
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0x650c=0,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=2,a1+0x5bf8=0x92620000,0x926201b0=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0x650c=1,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=8,a1+0x5bf8=0x92620000,0x926201b0=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=3.0 PPC_POKE=a1+0x650c=0,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x15,a1+0x5bf8=0x92620000,0x926201b0=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=3.0 PPC_POKE=a1+0x650c=1,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=7,a1+0x5bf8=0x92620000,0x926201b0=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,f1=1.5 PPC_POKE=a1+0x650c=0,0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=3,a1+0x5bf8=0x92620000,0x926201b0=1
#include "port/types.h"
struct TypeId { U32 value, mask; };
struct Level { S32 f0, id; };
struct Game { char p0[0x3a0]; GP(Level) level; };
struct Power { char p0[0x1b0]; S32 mode; bool Idle() { bool r = false; if (mode == 0 || mode == 5) r = true; return r; } };
struct Player;
extern "C" bool fn_8011707C(Player* p, TypeId* type, int kind, float range);
struct Player { char p0[0x5bf8]; GP(Power) power; char p5bfc[0x650c - 0x5bfc]; S32 magnet; bool Collect(TypeId* t, int k, float r) { return fn_8011707C(this, t, k, r); } };
extern "C" {
extern GP(Game) lbl_80404F64;            // game globals
extern TypeId lbl_803C5E5C[];            // type id {value, mask}
bool fn_8011707C(Player* p, TypeId* type, int kind, float range);   // collect pickups of one kind within range
}
// Player pickup sweep: collects every pickup kind within `range` (doubled while p+0x650c is set); kind 0x16 at two
// thirds of the range except in levels 2, 8 and 0x15, and kind 8 within 1 unit while the power mode (p+0x5bf8 ->
// +0x1b0) is 0 or 5. The results are ored together and the sum is never used.
extern "C" void fn_801188B0(Player* p, float range)
{
    if (p->magnet) range *= 2.0f;
    bool found = p->Collect(lbl_803C5E5C, 1, range);
    found |= p->Collect(lbl_803C5E5C, 4, range);
    found |= p->Collect(lbl_803C5E5C, 5, range);
    found |= p->Collect(lbl_803C5E5C, 3, range);
    found |= p->Collect(lbl_803C5E5C, 0xd, range);
    found |= p->Collect(lbl_803C5E5C, 6, range);
    found |= p->Collect(lbl_803C5E5C, 9, range);
    found |= p->Collect(lbl_803C5E5C, 0xa, range);
    found |= p->Collect(lbl_803C5E5C, 0xb, range);
    found |= p->Collect(lbl_803C5E5C, 0xc, range);
    found |= p->Collect(lbl_803C5E5C, 0x13, range);
    found |= p->Collect(lbl_803C5E5C, 0x14, range);
    if (lbl_80404F64->level->id != 2 && lbl_80404F64->level->id != 8 && lbl_80404F64->level->id != 0x15)
        found |= p->Collect(lbl_803C5E5C, 0x16, range * 0.6666667f);
    else
        found |= p->Collect(lbl_803C5E5C, 0x16, range);
    if (p->power->Idle())
        found |= p->Collect(lbl_803C5E5C, 8, 1.0f);
}
