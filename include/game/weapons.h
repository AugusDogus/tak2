#ifndef GAME_WEAPONS_H
#define GAME_WEAPONS_H
// Weapons: the definition records, the weapons an actor holds, the holder's inventory, and thrown or fired bodies.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "math/geom.h"
#include "game/array.h"
#include "game/collision.h"
#include "game/flags.h"
#include "game/ring.h"

class BoneChainSet;
class CActor;
class CMissile;
class Weapon;
class WeaponDef;
struct Instance;
struct ModelRef;
struct RayHit;

enum {
    kWeaponNone = 0x6A              // the empty slot of an inventory, also the number of slots
};

// WeaponDef::type, the rows of the weapon table (actors/weapon_table.cpp). The names are descriptive; a row without one is only
// known by its number. EnemyHit::kind and AreaAttackEvent::kind are of this type as well.
enum WeaponId {
    kWeaponAvatarClub = 0x00,
    kWeaponAvatarClub2 = 0x01,
    kWeaponBlowgunClub = 0x02,          // a blow with the blowgun
    kWeaponRattle = 0x03,
    kWeaponTiki = 0x04,
    kWeaponBolaHead = 0x05,
    kWeaponAcorn = 0x06,                // thrown by a squirrel, hurts no enemy but the shaman
    kWeaponGremlinSwim = 0x08,
    kWeaponCoconut = 0x0B,
    kWeaponGremlinSpit = 0x0C,
    kWeaponDartGreen = 0x0F,            // five darts, each with a second type 5 numbers higher
    kWeaponDartPurple = 0x10,
    kWeaponDartBlue = 0x11,
    kWeaponDartYellow = 0x12,
    kWeaponDartRed = 0x13,
    kWeaponDartGreenB = 0x14,
    kWeaponDartPurpleB = 0x15,
    kWeaponDartBlueB = 0x16,
    kWeaponDartYellowB = 0x17,
    kWeaponDartRedB = 0x18,
    kWeaponClaws = 0x19,
    kWeaponShamanFire = 0x1A,           // its model is null.dbl
    kWeaponSpawner = 0x1B,
    kWeaponClub = 0x1C,
    kWeaponGunkShot = 0x1D,
    kWeaponHappyShot = 0x1E,
    kWeaponFireBall = 0x1F,
    kWeaponFlameThrower = 0x20,
    kWeaponGrenade = 0x21,
    kWeaponHomingMissile = 0x22,
    kWeaponPea = 0x23,
    kWeaponBola = 0x24,
    kWeaponMervShot = 0x25,             // three of them come out of a MERV bola
    kWeaponBindBola = 0x26,             // the juju bola
    kWeaponGrapnelBola = 0x27,
    kWeaponMervBola = 0x28,
    kWeaponThwarkThrow = 0x29,
    kWeaponThwarkShot = 0x2A,
    kWeaponThwarkCharged = 0x2B,
    kWeaponThwarkThrow2 = 0x2C,
    kWeaponGroundBlow = 0x32,           // only as AreaAttackEvent::kind
    kWeaponMagicSphere = 0x35,
    kWeaponEgg = 0x36,                  // the enemies' code also uses it for every blast
    kWeaponSideways = 0x37,             // its hits have a normal 225 degrees from the fighter's heading
    kWeaponCannonSmall = 0x3B,          // of a power cannon
    kWeaponCannonLarge = 0x3C,
    kWeaponCatapultStone = 0x3D,
    kWeaponReturnedAcorn = 0x3E,
    kWeaponGuardianFlame = 0x40,        // the shots of the dream guardian have no model, only light and particles
    kWeaponGuardianFireball = 0x41,
    kWeaponDreamMana = 0x42,
    kWeaponDreamManaGift = 0x43,
    kWeaponFireballA = 0x45,            // caught and thrown back in the fight against the guardian
    kWeaponTlalocShot = 0x46,
    kWeaponImpSpawner = 0x47,
    kWeaponStalkerSpawner = 0x48,
    kWeaponFireballB = 0x49,            // held after the first catch
    kWeaponOctopus = 0x4A,
    kWeaponSpiderShot = 0x4B,
    kWeaponSpiderAnglerShot = 0x4C,
    kWeaponSpiderAnglerShot2 = 0x4D,
    kWeaponChaosStone = 0x4F,           // the two of the mini game Catapult Chaos
    kWeaponChaosStoneBackwards = 0x50,  // thrown to the rear
    kWeaponGuardianFlame2 = 0x51,
    kWeaponGuardianFireball4 = 0x52,
    kWeaponGuardianRapidFireball = 0x53,
    kWeaponJaguar = 0x54,               // of the avatar, kills at once
    kWeaponPiranha = 0x55,
    kWeaponPest = 0x56,                 // hovers before its owner
    kWeaponShot57 = 0x57,
    kWeaponShot58 = 0x58,
    kWeaponShot59 = 0x59,
    kWeaponFireball5A = 0x5A,
    kWeaponFireball5B = 0x5B,
    kWeaponFireballC = 0x5C,
    kWeaponFireballD = 0x5D,
    kWeaponPhoenixFireBall = 0x5E,
    kWeaponPhoenixGrenade = 0x5F,
    kWeaponPhoenixFlameThrower = 0x60,
    kWeaponPhoenixMissile = 0x61,
    kWeaponSkull = 0x62,                // kills at once
    kWeaponSarlac = 0x63,
    kWeaponSlakShot = 0x64,
    kWeaponSlakShot2 = 0x65,
    kWeaponGroundLightning = 0x66,
    kWeaponGroundPound = 0x67
};

// Where the holder has the weapon: the bone that Weapon__GetBone looks up.
enum WeaponPart {
    kPartHandLeft = 0,
    kPartHandRight = 1,
    kPartMouth = 2,
    kPartEyeball = 3,
    kPartMain = 4,
    kPartCannon = 5,
    kPartNamed = 6,             // the bone named in the weapon
    kPartRattle = 7,
    kPartHead = 8,
    kPartBarrel = 9,
    kPartPelvis = 10,
    kPartStaff = 11,
    kPartClub = 12,
    kPartJaw = 13,
    kPartBlowgun = 14,
    kPartThwark = 15,
    kPartHandRight2 = 16,
    kPartBicepLeft = 17,
    kPartClub1 = 18,
    kPartFootRight = 19,
    kPartFootLeft = 20,
    kPartNeck3 = 21,
    kPartNeck6 = 22,
    kPartTail1 = 23,
    kPartTentacle = 25,
    kPartWeapon = 26,
    kPartTongue = 27,
    kPartDreamshaker = 28
};

// What WeaponDef::GetKind returns, and WeaponRecord::kind.
enum WeaponKind {
    kWeaponMelee = 0,
    kWeaponProjectile = 1
};

// WeaponDef::flags. No code tests the ones with a number.
enum WeaponFlags {
    kWeaponFlag1 = 1,
    kWeaponAnimateWithOwner = 2,    // the model follows the owner's animation time
    kWeaponAtBoneStart = 4,         // held at the start of the bone, not at its end
    kWeaponFlags38 = 0x38,
    kWeaponLaunchLevel = 0x40,      // the launch direction loses its height
    kWeaponKeepGrowing = 0x80,      // the scale may pass 1
    kWeaponGrowByFactor = 0x100,    // growRate is relative to the scale
    kWeaponHolographic = 0x200,
    kWeaponIgnoreHits = 0x400,      // the missile does not react to what it touches
    kWeaponHeldEmitter = 0x800,     // the trail emitter also runs on the held weapon
    kWeaponFixedAngles = 0x1000,    // the missile starts with the definition's angles
    kWeaponSpin = 0x2000,           // the missile turns a bone, see ProjectileRecord::spinRate
    kWeaponFollowActor = 0x4000     // held at the actor's rotation instead of the hand bone's
};

// Hit data of a melee weapon in the weapon table.
struct MeleeRecord {
    F32 damage;
    F32 force;
    Vec3Data start;                 // 0x08, ends of the blade in the weapon's frame
    Vec3Data end;                   // 0x14
    GP(char) hitEffect;             // 0x20
    GP(char) hitSound;              // 0x24
};
SIZE_CHECK(MeleeRecord, 0x28);
OFFSET_CHECK(MeleeRecord, hitEffect, 0x20);

typedef void (*MissileFn)(CMissile*);
typedef void (*MissileThinkFn)(CMissile*, F32* nextPuffTime);
typedef void (*MissileHitFn)(CMissile*, Vec3f* point, Vec3f* normal, CActor* hit);

// Projectile data in the weapon table.
struct ProjectileRecord {
    U16 launchFrame;                // the shot waits until the animation of the holder is past this frame
    U16 unk_02;
    Vec3Data launchOffset;             // 0x04, added to the launch direction
    F32 speed;                      // 0x10
    S32 addOwnerVelocity;           // 0x14
    Vec3Data unk_18;
    F32 shadowRadius;               // 0x24, 0: no shadow
    F32 unk_28;
    S32 unk_2C;
    Vec3Data spinRate;                 // 0x30
    GP(char) spinBone;              // 0x3C
    F32 density;                    // 0x40
    GP(char) surface;               // 0x44, surface type of the body
    F32 life;                       // 0x48, seconds
    F32 breakSpeed;                 // 0x4C, slower impacts bounce; 0: every impact counts
    F32 damage;                     // 0x50, also the power of the blast
    F32 force;                      // 0x54, also the radius of the blast; half of it gets the full power
    GP(char) puffEffect;            // 0x58
    GP(char) trailEmitter;          // 0x5C
    F32 puffInterval;               // 0x60
    GP(char) hitEffect;             // 0x64
    GP(char) muzzleEffect;          // 0x68
    GP(char) blockEffect;           // 0x6C
    GP(char) fireSound;             // 0x70
    GP(char) flySound;              // 0x74
    GP(char) bounceSound;           // 0x78
    GP(char) hitSound;              // 0x7C
    GP(char) unk_80;                // a sound, only the gunk shot has it
    S32 unk_84;
    MissileFn onLaunch;             // 0x88
    MissileHitFn onImpact;          // 0x8C
    MissileHitFn onWater;           // 0x90
    MissileThinkFn onThink;         // 0x94
    F32 unk_98;
};
SIZE_CHECK(ProjectileRecord, 0x9C);
OFFSET_CHECK(ProjectileRecord, spinBone, 0x3C);
OFFSET_CHECK(ProjectileRecord, trailEmitter, 0x5C);
OFFSET_CHECK(ProjectileRecord, onThink, 0x94);

// Part of a weapon table row that a definition is made from.
struct WeaponParams {
    S32 type;
    U32 flags;                      // WeaponFlags
    S32 modelId;                    // 0x08, filled in from the row's model name
    U32 excludeLayers;              // 0x0C, layers that a melee weapon does not hit
    Vec3Data offset;                // 0x10
    Vec3Data angles;                // 0x1C
    Vec3Data size;                  // 0x28
    F32 startScale;                 // 0x34
    F32 growRate;                   // 0x38
    F32 unk_3C;
    S32 maxCount;                   // 0x40
    F32 gravity;                    // 0x44
    GP(void) record;                // 0x48, MeleeRecord or ProjectileRecord
};
SIZE_CHECK(WeaponParams, 0x4C);

// Row of the weapon table.
struct WeaponRecord {
    GP(char) model;
    S32 unk_04;                     // non-zero: the model is looked up in the first of the two databases
    S32 kind;                       // 0x08, WeaponKind
    S32 unk_0C;
    unsigned long long levels;      // 0x10, one bit for each level that needs the weapon
    WeaponParams params;            // 0x18
    S32 unk_64;
};
SIZE_CHECK(WeaponRecord, 0x68);
OFFSET_CHECK(WeaponRecord, params, 0x18);

// Definition of a weapon type, made from a table row. Descriptive name. The vtable pointer is at 0x48.
class WeaponDef {
public:
    S32 type;                       // 0x00, -1 before Init
    S32 modelId;                    // 0x04, 0: no model
    Vec3f offset;                   // 0x08, from the hand
    Vec3f angles;                   // 0x14
    Vec3f size;                     // 0x20, box of a melee weapon, margin of a missile's box
    F32 startScale;                 // 0x2C
    F32 growRate;                   // 0x30
    F32 unk_34;
    S32 maxCount;                   // 0x38
    F32 gravity;                    // 0x3C
    U32 flags;                      // 0x40, WeaponFlags
    Flags excludeLayers;            // 0x44, layers that a melee weapon does not hit

    WeaponDef();                                                        // 0x8008478C
    virtual ~WeaponDef();                                               // slot 0, 0x800847B0
    virtual int GetKind() = 0;                                          // slot 1, WeaponKind
    virtual void Init(const WeaponParams* params);                      // slot 2, 0x800847E4
    virtual Weapon* Create() = 0;                                       // slot 3
    virtual void InitRecord(void* record) = 0;                          // slot 4
};
SIZE_CHECK(WeaponDef, 0x4C);
OFFSET_CHECK(WeaponDef, growRate, 0x30);
OFFSET_CHECK(WeaponDef, flags, 0x40);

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

// Mass and surface of a missile's body.
struct MissileBodyDef {
    F32 density;
    S32 surface;
};

// The part of a projectile definition that a flying missile uses.
struct MissileDef {
    F32 life;                       // 0x00
    F32 breakSpeed;                 // 0x04
    F32 damage;                     // 0x08, also the power of the blast
    F32 force;                      // 0x0C, also the radius of the blast; half of it gets the full power
    F32 shadowRadius;               // 0x10
    F32 unk_14;
    S32 unk_18;
    GP(char) puffEffect;            // 0x1C, spawned every puffInterval seconds
    GP(char) trailEmitter;          // 0x20
    F32 puffInterval;               // 0x24
    GP(char) hitEffect;             // 0x28
    GP(char) muzzleEffect;          // 0x2C
    GP(char) blockEffect;           // 0x30
    GP(char) fireSound;             // 0x34
    GP(char) flySound;              // 0x38
    GP(char) bounceSound;           // 0x3C
    GP(char) hitSound;              // 0x40
    GP(char) unk_44;
    S32 unk_48;
    MissileFn onLaunch;             // 0x4C
    MissileHitFn onImpact;          // 0x50
    MissileHitFn onWater;           // 0x54
    MissileThinkFn onThink;         // 0x58
    F32 unk_5C;
    U32 flags;                      // 0x60, WeaponFlags
    GP(ProjectileRecord) record;    // 0x64
};
SIZE_CHECK(MissileDef, 0x68);
OFFSET_CHECK(MissileDef, hitEffect, 0x28);
OFFSET_CHECK(MissileDef, onLaunch, 0x4C);
OFFSET_CHECK(MissileDef, record, 0x64);

// Definition of a weapon that fires missiles. Descriptive name.
class ProjectileWeaponDef : public WeaponDef {
public:
    U32 launchFrame;                // 0x4C
    Vec3f launchOffset;             // 0x50
    F32 speed;                      // 0x5C
    S32 addOwnerVelocity;           // 0x60
    Vec3f unk_064;
    MissileBodyDef body;            // 0x70
    MissileDef missile;             // 0x78
    F32 unk_0E0;

    ProjectileWeaponDef();                                              // 0x800805B4
    ProjectileWeaponDef(const ProjectileWeaponDef& other) asm("ProjectileWeaponDef__copy_ctor");    // 0x80182FF0
    virtual ~ProjectileWeaponDef();                                     // slot 0, 0x800805F0
    virtual int GetKind();                                              // slot 1, 0x8018319C
    virtual Weapon* Create();                                           // slot 3, 0x80080620
    virtual void InitRecord(void* record);                              // slot 4, 0x80080664
};
SIZE_CHECK(ProjectileWeaponDef, 0xE4);
OFFSET_CHECK(ProjectileWeaponDef, speed, 0x5C);
OFFSET_CHECK(ProjectileWeaponDef, missile, 0x78);

// A weapon in an inventory: its model, posed at the hand of the holder. Descriptive name. The vtable pointer is at 0x50.
class Weapon {
public:
    GP(WeaponDef) def;              // 0x00
    S32 count;                      // 0x04, shots left
    F32 unk_08;
    S32 deflected;                  // 0x0C, the last missile hit an actor that blocks it
    char boneName[0x20];            // 0x10, for the part that goes by a name; the length is a guess
    GP(Instance) model;             // 0x30, hidden (bit 0 of its state) while the weapon is not in use
    GP(BoneChainSet) chains;        // 0x34
    U32 emitter;                    // 0x38, id of an Emitter
    Vec3f chainVelocity;            // 0x3C
    S32 resetChains;                // 0x48
    F32 scale;                      // 0x4C

    Weapon(WeaponDef* def);                                             // 0x8008495C
    virtual ~Weapon();                                                  // slot 0, 0x80084B78
    // Called every frame, with *fire set when a shot is due. target may be 0; for keepSpeed see
    // ProjectileWeaponDef__FireMissile.
    virtual void Update(CActor* owner, int part, int active, Vec3f* dir, short ticks, S32* fire, float power,
                        Vec3f* target, int keepSpeed) = 0;    // slot 1
    virtual void DetachMissiles(CActor* owner, Weapon* weapon) = 0;     // slot 2
    virtual int TestHit(CActor* owner, RayHit* hit, RingRef<CActor>* ignore) = 0;// slot 3
    virtual float GetDamage() = 0;                                      // slot 4
    virtual float GetForce() = 0;                                       // slot 5
};
SIZE_CHECK(Weapon, 0x54);
OFFSET_CHECK(Weapon, model, 0x30);
OFFSET_CHECK(Weapon, scale, 0x4C);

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
                        Vec3f* target, int keepSpeed) asm("MeleeWeapon__Update");  // slot 1, 0x8007777C
    virtual void DetachMissiles(CActor* owner, Weapon* weapon);         // slot 2, 0x80182630
    virtual int TestHit(CActor* owner, RayHit* hit, RingRef<CActor>* ignore);// slot 3, 0x80074D00
    virtual float GetDamage();                                          // slot 4, 0x80182634
    virtual float GetForce();                                           // slot 5, 0x80182658
};
SIZE_CHECK(MeleeWeapon, 0xE0);
OFFSET_CHECK(MeleeWeapon, box, 0x88);
OFFSET_CHECK(MeleeWeapon, rotation, 0xB0);

// A held weapon that fires missiles. Descriptive name.
class ProjectileWeapon : public Weapon {
public:
    ProjectileWeapon(ProjectileWeaponDef* def);                         // 0x80080EC4
    virtual ~ProjectileWeapon();                                        // slot 0, 0x801831A4
    virtual void Update(CActor* owner, int part, int active, Vec3f* dir, short ticks, S32* fire, float power,
                        Vec3f* target, int keepSpeed) asm("ProjectileWeapon__Update"); // slot 1, 0x80080F60
    virtual void DetachMissiles(CActor* owner, Weapon* weapon);         // slot 2, 0x8008152C
    virtual int TestHit(CActor* owner, RayHit* hit, RingRef<CActor>* ignore);// slot 3, 0x80080F58
    virtual float GetDamage();                                          // slot 4, 0x801831D4
    virtual float GetForce();                                           // slot 5, 0x801831F8
};
SIZE_CHECK(ProjectileWeapon, 0x54);

// The definitions of all weapons that the level uses, sorted by type. Descriptive name.
struct WeaponRegistry {
    GP(Array<WeaponDef*>) defs;
    S32 ownsDefs;
};
SIZE_CHECK(WeaponRegistry, 0x8);

// The weapons an actor carries. Descriptive name.
struct WeaponInventory {
    GP(WeaponRegistry) registry;
    GP(Weapon) slots[kWeaponNone];      // 0x004, slot 0 stays empty
    S32 current;                            // 0x1AC, kWeaponNone: nothing selected

    WeaponInventory(WeaponRegistry* registry);                          // 0x80086240
    ~WeaponInventory();                                                 // 0x80086274
};
SIZE_CHECK(WeaponInventory, 0x1B0);
OFFSET_CHECK(WeaponInventory, current, 0x1AC);

extern "C" {
extern WeaponRecord gWeaponTable[];         // the weapon table
extern U32 gWeaponTableCount;                    // number of rows
extern GP(CActor) gNextMissileOwner;             // owner of the next missile, when it is not the one that fires
}

#endif
