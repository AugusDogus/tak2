#ifndef GAME_MISSILE_H
#define GAME_MISSILE_H

#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/floater.h"
#include "game/rigid_body.h"
#include "game/weapons.h"

class CPickup;
struct Light;

// A rigid body that comes from a weapon. The type name is original, the C by analogy.
class CWeapon : public CRigidBody {
public:
    S32 surfaceType;                // 0x348
    GP(Weapon) weapon;              // 0x34C, the weapon that fired it

    CWeapon(const TypeId& type);                                        // 0x80083D00
    virtual const char* GetTypeName();                                  // slot 4, 0x80084780
    virtual ~CWeapon();                                                 // slot 6, 0x80182F64
    virtual void UpdateModel();                                           // slot 12, 0x80182FC0
    virtual int GetSaveSize();                                            // slot 22, 0x80084664
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x800846A0
    virtual void BeginStep();                               // slot 25, 0x800843D8
    virtual void Setup(ModelRef* model, const MissileBodyDef* body, Weapon* weapon);// slot 48, 0x80083D64
    virtual CActor* GetActor();                               // RigidBodyInterface slot 5, 0x80182FEC
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part); // RigidBodyInterface slot 11, 0x80182FE4
};
SIZE_CHECK(CWeapon, 0x350);
OFFSET_CHECK(CWeapon, weapon, 0x34C);
#ifdef UNIT_COPIES       // see game/unit.h
inline CWeapon::~CWeapon() {}
inline void CWeapon::UpdateModel() { CProtagonist::Animate(0); }
inline int CWeapon::GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part) { return surfaceType; }
inline CActor* CWeapon::GetActor() { return this; }
#endif

// Definition of a weapon that fires missiles. Descriptive name.
class ProjectileWeaponDef : public WeaponDef {
public:
    U32 launchFrame;                // 0x4C
    Vec3f launchOffset;             // 0x50
    F32 speed;                      // 0x5C
    S32 addOwnerVelocity;           // 0x60
    Vec3f unk_064;                  // never read, as unk_0E0
    MissileBodyDef body;            // 0x70
    MissileDef missile;             // 0x78
    F32 unk_0E0;

    ProjectileWeaponDef();                                              // 0x800805B4
    virtual ~ProjectileWeaponDef();                                     // slot 0, 0x800805F0
    virtual int GetKind();                                              // slot 1, 0x8018319C
    virtual Weapon* Create();                                           // slot 3, 0x80080620
    virtual void InitRecord(void* record);                              // slot 4, 0x80080664
};
SIZE_CHECK(ProjectileWeaponDef, 0xE4);
OFFSET_CHECK(ProjectileWeaponDef, speed, 0x5C);
OFFSET_CHECK(ProjectileWeaponDef, missile, 0x78);
#ifdef UNIT_COPIES       // see game/unit.h
inline int ProjectileWeaponDef::GetKind() { return kWeaponProjectile; }
#endif

// A held weapon that fires missiles. Descriptive name.
class ProjectileWeapon : public Weapon {
public:
    ProjectileWeapon(ProjectileWeaponDef* def);                         // 0x80080EC4
    virtual ~ProjectileWeapon();                                        // slot 0, 0x801831A4
    virtual void Update(CActor* owner, int part, int active, Vec3f* dir, short ticks, S32* fire, float power,
                        Vec3f* target, int keepSpeed); // slot 1, 0x80080F60
    virtual void DetachMissiles(CActor* owner, Weapon* weapon);         // slot 2, 0x8008152C
    virtual int TestHit(CActor* owner, RayHit* hit, RingRef<CActor>* ignore);// slot 3, 0x80080F58
    virtual float GetDamage();                                          // slot 4, 0x801831D4
    virtual float GetForce();                                           // slot 5, 0x801831F8
#ifdef UNIT_COPIES
    ProjectileWeaponDef* GetDef();                                      // 0x8018321C
#endif
};
SIZE_CHECK(ProjectileWeapon, 0x54);
#ifdef UNIT_COPIES       // see game/unit.h
inline ProjectileWeapon::~ProjectileWeapon() {}
inline float ProjectileWeapon::GetDamage() { return GetDef()->missile.damage; }
inline float ProjectileWeapon::GetForce() { return GetDef()->missile.force; }
// The definition as the class it has in this weapon.
inline ProjectileWeaponDef* ProjectileWeapon::GetDef() { return (ProjectileWeaponDef*)(WeaponDef*)def; }
#endif

// A thrown or fired object in flight. The type name is original, the C by analogy.
class CMissile : public CWeapon {
public:
    Vec3f wanderDirection;          // 0x350, a piranha flies that way: the launch direction, then the way to a random point; also set for a pest, which does not use it
    F32 wanderTime;                 // 0x35C
    F32 endTime;                    // 0x360
    F32 startTime;                  // 0x364
    F32 nextPuffTime;               // 0x368
    GP(MissileDef) def;             // 0x36C
    U32 emitter;                    // 0x370, id of an Emitter
    GP(CActor) owner;               // 0x374, whoever fired or last deflected it
    BallisticPath path;             // 0x378
    GP(GroundShadow) shadow;        // 0x3B4
    Vec3f lastPosition;             // 0x3B8, start of the next sweep
    GP(CPickup) carried;            // 0x3C4, thrown pickup that moves with the missile
    char unk_3C8[0xC];
    Flags passLayers;               // 0x3D4, layers that it passes through
    S32 unk_3D8;                    // set to 1, never read
    GP(CActor) target;              // 0x3DC
    Vec3f unk_3E0;                  // set to 0, never read
    char unk_3EC[0x30];
    F32 waterHeight;                // 0x41C
    GP(Light) trailLight;           // 0x420
    S32 hasOwnDamage;               // 0x424, use ownDamage instead of the weapon's
    F32 ownDamage;                  // 0x428, model property fDartDamage
    S32 impactPending;              // 0x42C, impact found by the physics, reported after the sweep
    Vec3f impactPoint;              // 0x430
    Vec3f impactNormal;             // 0x43C
    GP(CActor) impactActor;         // 0x448
    S32 dead;                       // 0x44C
    S32 hit;                        // 0x450, set for the rest of the frame
    S32 checkWater;                 // 0x454
    S32 inWater;                    // 0x458
    S32 skipThink;                  // 0x45C, do not call MissileDef::onThink: it has bounced off somebody
    S32 skipImpact;                 // 0x460, do not call MissileDef::onImpact
    S32 sound;                      // 0x464, handle of the flying sound
    U8 spinBone;                    // 0x468, 0xFF: none
    Vec3f spinAngles;               // 0x46C

    CMissile();                                                         // 0x8007811C
    CMissile(ModelRef* model, const MissileBodyDef* body, MissileDef* def, Weapon* weapon, CActor* owner,
             Vec3f* position);                              // 0x800781D0
    virtual const char* GetTypeName();                                  // slot 4, 0x800805A8
    virtual ~CMissile();                                                // slot 6, 0x80078328
    virtual void PreUpdate();                                           // slot 14, 0x80079DB4
    virtual int GetSaveSize();                                            // slot 22, 0x8008020C
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x80080248
    virtual void BeginStep();                               // slot 25, 0x80078BC4
    virtual void EndStep(F32 dt);                               // slot 27, 0x8007911C
    virtual int ResolveContact(CActor* other, Contact* contact, int arg);  // slot 31, 0x8007A06C
    virtual void OnTouched(CActor* other, Contact* contact);      // slot 33, 0x80078600
    virtual void PlayFlySound(const char* name);                        // slot 49, 0x800785D0
    virtual ActorInterface* GetIgnoredInterface();                       // RigidBodyInterface slot 18, 0x8007A11C
};
SIZE_CHECK(CMissile, 0x478);
OFFSET_CHECK(CMissile, def, 0x36C);
OFFSET_CHECK(CMissile, shadow, 0x3B4);
OFFSET_CHECK(CMissile, carried, 0x3C4);
OFFSET_CHECK(CMissile, waterHeight, 0x41C);
OFFSET_CHECK(CMissile, impactActor, 0x448);
OFFSET_CHECK(CMissile, spinAngles, 0x46C);

// A search for targets in a cone, the data of the events 0x200E2 (bolas), 0x2012E (piranhas) and EVENT_FIND_PREY: actors offer themselves with
// TargetSearch__Consider. With 0x2012F (pests) only position and bestDistanceSq count: enemies that near catch fire.
struct TargetSearch {
    Vec3f position;
    F32 heading;                    // 0x0C
    F32 pitch;                      // 0x10
    F32 range;                      // 0x14
    F32 bestDistanceSq;             // 0x18
    F32 keepDistanceSq;             // 0x1C
    F32 headingCone;                // 0x20, half angles
    F32 pitchCone;                  // 0x24
    GP(CActor) target;              // 0x28, the present target, then the best one
    S32 keepTarget;                 // 0x2C, not 0: a better target wins up to keepDistanceSq, a worse one never
};
SIZE_CHECK(TargetSearch, 0x30);

#endif
