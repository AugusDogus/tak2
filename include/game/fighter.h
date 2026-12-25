#ifndef GAME_FIGHTER_H
#define GAME_FIGHTER_H
// A mover with weapons.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/floater.h"
#include "game/ring.h"
#include "game/weapons.h"

// Mover with weapons (original name, printed with its size).
class CFighter : public CMover {
public:
    WeaponInventory weapons;        // 0x5CC
    S32 weaponPart;                 // 0x77C, part of the body that holds the weapon, number of a bone name in Weapon__GetBone
    S32 weaponEnabled;              // 0x780, Fighter__EnableWeapon
    S32 disableOnHit;               // 0x784, a hit turns the weapon off
    F32 firePower;                  // 0x788
    S32 fireLob;                    // 0x78C, in a high arc: launched upwards, lands at the target
    S32 firePending;                // 0x790, shoots in the next update
    Vec3f fireTarget;               // 0x794
    S32 hasFireTarget;              // 0x7A0
    RingRef<CActor> hitActors;      // 0x7A4, hit since the weapon was enabled, not hit again
    U32 emitter;                    // 0x7AC, id of an Emitter
    Vec3f spherePos;                // 0x7B0, of the effect "Sphere" at sphereBone
    U8 sphereBone;                  // 0x7BC, bone "handleft"
    S32 maxPiranhas;                // 0x7C0, as many may chase it at a time
    S32 numPiranhas;                // 0x7C4, that chase it now

    CFighter();                                                             // 0x80092A8C
    CFighter(const TypeId& id);                                             // 0x80092B50
    virtual const char* GetTypeName();                                      // slot 4, 0x80093CF0
    virtual ~CFighter();                                                    // slot 6, 0x80092C0C
    virtual void UpdateModel();                                               // slot 12, 0x80093134
    virtual void PreUpdate();                                               // slot 14, 0x800933A8
    virtual int GetSaveSize();                                                // slot 22, 0x80093B58
    virtual int SaveRestore(void* record, int save);                          // slot 23, 0x80093B94
    virtual int Setup();                                               // slot 45, 0x80092DFC
    virtual int IsDead();                                              // slot 65, 0x80093D14: is dead
    virtual void OnPiranhaBite();                                             // slot 66, 0x80093D1C: sends itself event 0x2000F
    virtual void SetOnFire();                                             // slot 67, 0x80093D64
};
SIZE_CHECK(CFighter, 0x7C8);
OFFSET_CHECK(CFighter, weaponPart, 0x77C);
OFFSET_CHECK(CFighter, firePower, 0x788);
OFFSET_CHECK(CFighter, fireTarget, 0x794);
OFFSET_CHECK(CFighter, emitter, 0x7AC);
OFFSET_CHECK(CFighter, maxPiranhas, 0x7C0);

#endif
