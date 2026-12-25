#ifndef GAME_MELEE_WEAPON_H
#define GAME_MELEE_WEAPON_H
// Weapons that hit while they are swung.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/geom.h"
#include "game/collision.h"
#include "game/weapons.h"

// Definition of a melee weapon. Descriptive name.
class MeleeWeaponDef : public WeaponDef {
public:
    GP(MeleeRecord) record;         // 0x4C
    Vec3f start;                    // 0x50
    Vec3f end;                      // 0x5C
    F32 damage;                     // 0x68
    F32 force;                      // 0x6C

    MeleeWeaponDef();                                                   // 0x800748F8
    virtual ~MeleeWeaponDef();                                          // slot 0, 0x80074948
    virtual int GetKind();                                              // slot 1, 0x80182628
    virtual Weapon* Create();                                           // slot 3, 0x80074978
    virtual void InitRecord(void* record);                              // slot 4, 0x800749BC
};
SIZE_CHECK(MeleeWeaponDef, 0x70);
OFFSET_CHECK(MeleeWeaponDef, record, 0x4C);
#ifdef UNIT_COPIES       // see game/unit.h
inline int MeleeWeaponDef::GetKind() { return 0; }
#endif

// The two ends of the blade of a melee weapon.
struct Blade : Segment {
    ~Blade() {}
};

// A held weapon that hits by its own box while it is swung. Descriptive name.
class MeleeWeapon : public Weapon {
public:
    S32 active;                     // 0x54
    Blade lastBlade;                // 0x58, in the previous frame
    Blade blade;                    // 0x70
    ObbShape box;                   // 0x88, its frame is the next two members
    Mtx33 rotation;                 // 0xB0
    Vec3f center;                   // 0xD4

    MeleeWeapon(MeleeWeaponDef* def);                                   // 0x80074A4C
    virtual ~MeleeWeapon();                                             // slot 0, 0x80074CB4
    virtual void Update(CActor* owner, int part, int active, Vec3f* dir, short ticks, S32* fire, float power,
                        Vec3f* target, int keepSpeed);  // slot 1, 0x8007777C
    virtual void DetachMissiles(CActor* owner, Weapon* weapon);         // slot 2, 0x80182630
    virtual int TestHit(CActor* owner, RayHit* hit, RingRef<CActor>* ignore);// slot 3, 0x80074D00
    virtual float GetDamage();                                          // slot 4, 0x80182634
    virtual float GetForce();                                           // slot 5, 0x80182658
#ifdef UNIT_COPIES
    MeleeWeaponDef* GetDef();                                           // 0x8018267C
#endif
};
SIZE_CHECK(MeleeWeapon, 0xE0);
OFFSET_CHECK(MeleeWeapon, box, 0x88);
OFFSET_CHECK(MeleeWeapon, rotation, 0xB0);
#ifdef UNIT_COPIES       // see game/unit.h
inline void MeleeWeapon::DetachMissiles(CActor* owner, Weapon* weapon) {}
inline float MeleeWeapon::GetDamage() { return GetDef()->damage; }
inline float MeleeWeapon::GetForce() { return GetDef()->force; }
inline MeleeWeaponDef* MeleeWeapon::GetDef() { return (MeleeWeaponDef*)def; }
#endif

#endif
