// CFighter, the mover with weapons: selecting, swinging and firing them, the actors a swing has hit, and saving.
#define OWNS_80092A8C
#include "game/functions.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/ring.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"
#include "math/geom.h"

// CFighter::fireBone: the part of the model that holds the weapon, with the bone that Weapon__GetBone looks up.
enum WeaponPart {
    kPartHandLeft = 0,          // "handleft"
    kPartHandRight = 1,         // "handright"
    kPartMouth = 2,             // "mouth"
    kPartCannon = 5,            // "cannon"
    kPartHead = 8,              // "head"
    kPartBarrel = 9,            // "Barrel"
    kPartJaw = 13,              // "jaw"
    kPartThwark = 15,           // "thwark"
    kPartTenticle = 25,         // "tenticle6a"
    kPartWeapon = 26,           // "weapon"
    kPartTongue = 27            // "tongue3"
};

// Weapon types with a special treatment here (WeaponDef::type).
enum {
    kWeaponGremlinSwim = 0x08,
    kWeaponMagicSphere = 0x35,
    kWeaponSideways = 0x37,     // its hits have a normal 225 degrees from the fighter's heading
    kWeaponCatapultStone = 0x3B
};

// What a fighter saves in front of the data of CMover.
struct FighterRecord {
    enum { kMagic = 0x12345678 };

    U32 magic;
    F32 firePower;
    U32 weaponType;             // 0x08, kWeaponNone: nothing selected
    U32 fireBone;               // 0x0C
    Vec3f fireTarget;           // 0x10
    unsigned weaponEnabled : 1; // 0x1C
    unsigned disableOnHit : 1;
    unsigned firePending : 1;
    unsigned fireStraightUp : 1;
    unsigned hasFireTarget : 1;
};
SIZE_CHECK(FighterRecord, 0x20);

extern "C" {
Vec3f GetWeaponPos(Weapon* weapon, CActor* owner, int part, U8* bone) asm("Weapon__GetBonePos");

void CFighter__AddWeapon(CFighter* self, int type);
int CFighter__SelectWeapon(CFighter* self, int type);
int CFighter__IsWeaponEnabled(CFighter* self);
void CFighter__EnableWeapon(CFighter* self, int enable);
Vec3f CFighter__GetWeaponPos(CFighter* self);
int CFighter__OwnSaveSize(CFighter* self);
}

// Members in CFighter::unk_7B0: where the effect of the magic sphere is, and the bone it follows.
#define SPHERE_POS(self) OFF(Vec3f, self, 0x7B0)
#define SPHERE_BONE(self) OFF(U8, self, 0x7BC)

static inline Weapon* SelectedWeapon(CFighter* self) { return (Weapon*)WeaponInventory__GetCurrent((char*)&self->weapons, 1); }
static inline U32 NumSlots() { return kWeaponNone; }
static inline Weapon* WeaponInSlot(CFighter* self, U32 i) { return i >= kWeaponNone ? (Weapon*)0 : (Weapon*)self->weapons.slots[i]; }

static inline int FindActor(const RingRef<CActor>& actors, CActor* actor)
{
    if (!actors.r) return -1;
    unsigned n = actors.r->count;
    for (unsigned i = 0; i < n; i++)
        if (actors.r->At(i) == actor) return i;
    return -1;
}
static inline void FreeActors(RingRef<CActor>& actors)
{
    actors.Clear();
    actors.r->Free();
}

CFighter::CFighter() : CMover(kClass_Fighter[0]), weapons(0), parts(8, 8)
{
    unk_7C0 = 3;
    unk_7C4 = 0;
    emitter = 0;
}

CFighter::CFighter(const TypeId& id) : CMover(id), weapons(0), parts(8, 8)
{
    unk_7C0 = 3;
    unk_7C4 = 0;
    emitter = 0;
}

// Missiles that are still in flight lose their owner.
CFighter::~CFighter()
{
    if (emitter) {
        ParticleEmitter__Kill((void*)emitter);
        emitter = 0;
    }
    for (U32 i = 0; i < NumSlots(); i++) {
        Weapon* weapon = WeaponInSlot(this, i);
        if (weapon && weapon->def->GetKind() == kWeaponProjectile) weapon->DetachMissiles(this, weapon);
    }
}

// Setup: the name of the actor decides where it holds its weapon, and for some which weapon it has.
int CFighter::Simple_v45()
{
    if (!CMover::Simple_v45()) return 0;
    category |= kLayer02000000;
    weapons.registry = &gWorld->weapons;
    firePending = 0;
    unk_780 = 0;
    unk_784 = 0;
    fireTarget.Set(0.0f, 0.0f, 0.0f);
    hasFireTarget = 0;
    if (strcasecmp(name, "dart shooter") == 0 || strcasecmp(name, "DartShooter") == 0) fireBone = kPartBarrel;
    if (strcasecmp(name, "monkey") == 0) fireBone = kPartHandRight;
    if (strcasecmp(name, "pinz") == 0) {
        fireBone = kPartThwark;
    } else if (strcasecmp(name, "needlz") == 0) {
        fireBone = kPartThwark;
    } else if (strcasecmp(name, "phoenix") == 0) {
        fireBone = kPartJaw;
    } else if (strcasecmp(name, "plantmini") == 0) {
        fireBone = kPartHead;
    } else if (strcasecmp(name, "trap") == 0) {
        fireBone = kPartJaw;
    } else if (strcasecmp(name, "catapult") == 0) {
        fireBone = kPartHandRight;
    } else if (strcasecmp(name, "boar") == 0) {
        fireBone = kPartJaw;
    } else if (strcasecmp(name, "guardian") == 0) {
        fireBone = kPartJaw;
    } else if (strcasecmp(name, "tlalocguardian") == 0) {
        fireBone = kPartJaw;
    } else if (strncasecmp(name, "gremlinswim", 11) == 0) {
        fireBone = kPartHead;
        CFighter__AddWeapon(this, kWeaponGremlinSwim);
        CFighter__SelectWeapon(this, kWeaponGremlinSwim);
        unk_784 = 1;
    } else if (strcasecmp(name, "powercannon") == 0) {
        fireBone = kPartCannon;
        CFighter__AddWeapon(this, kWeaponCatapultStone);
        CFighter__SelectWeapon(this, kWeaponCatapultStone);
        unk_784 = 0;
    } else if (strncasecmp(name, "gremlin", 7) == 0) {
        unk_784 = 0;
        fireBone = kPartHead;
    } else if (strncasecmp(name, "tenticlecannon", 14) == 0) {
        fireBone = kPartWeapon;
    } else if (strncasecmp(name, "pitmonster", 10) == 0) {
        fireBone = kPartTongue;
    }
    if (strcasecmp(name, "squirrel") == 0) fireBone = kPartHandRight;
    emitter = 0;
    CActor__GetBoneMatrix(this, "handleft", &SPHERE_BONE(this));
    return 1;
}

// Moves the selected weapon with the model and fires it if a shot is pending. After a shot no weapon is selected.
void CFighter::Actor_v12()
{
    CMover::Actor_v12();
    Weapon* weapon = SelectedWeapon(this);
    if (weapon) {
        Vec3f dir;
        Vec3f* target = 0;
        Vec3f* aim = 0;
        if (firePending) {
            Weapon__Show((char*)weapon);
            if (hasFireTarget) {
                dir = fireTarget - CFighter__GetWeaponPos(this);
                dir.Normalize();
                aim = &dir;
                if (fireStraightUp) dir.Set(0.0f, 1.0f, 0.0f);
                // Only a weapon with gravity is told the target.
                if (!(__builtin_fabsf(weapon->def->gravity) < 1e-7f)) target = &fireTarget;
            }
        }
        weapon->Update(this, fireBone, unk_780, aim, (short)(gTime.dt * (float)kScriptTicksPerSecond), &firePending, firePower, target,
                       fireStraightUp == 0);
        if (firePending) {
            weapons.current = kWeaponNone;
            firePending = 0;
        }
    }
}

// Tests what the selected weapon touches. A melee weapon hits each actor only once until it is disabled: parts holds the
// actors that it has hit. The magic sphere has an effect above the left hand while its model is visible.
void CFighter::Actor_v14()
{
    CMover::Actor_v14();
    if (!envActive || !gTime.mode || !gTime.stepMs) return;
    Weapon* weapon = SelectedWeapon(this);
    if (weapon) {
        RayHit hit;
        if (weapon->TestHit(this, &hit, &parts) && hit.actor) {
            // The registers come out right only with this block as a loop that runs once.
            do {
                if (weapon->def->GetKind() == kWeaponMelee && FindActor(parts, hit.actor) != -1) break;
                if (weapon->def->type == kWeaponSideways) {
                    float ownYaw = angles.y;
                    float yaw = Rad(225.0f) + ownYaw;
                    hit.normal.Set(sinf(yaw), 0.0f, cosf(yaw));
                }
                parts.Add(hit.actor);
                S32 result;
                result = 0;
                // The last argument should be hit.surface, the original passes the pointer to the contact.
                ((CProtagonist*)(CActor*)hit.actor)->Protagonist_v35(this, weapon, &hit.pos, &hit.normal, weapon->GetDamage(),
                    weapon->GetForce(), (char*)&hit.actor->vel, &result, (int)hit.contact);
                if (unk_784) CFighter__EnableWeapon(this, 0);
                if (weapon->def->GetKind() == kWeaponMelee) MeleeWeapon__PlayHitEffects(weapon, &hit.pos);
            } while (0);
        }
        if (weapon->def->type == kWeaponMagicSphere) {
            const char* effect = "Sphere";
            SPHERE_POS(this) = CActor__GetBonePos(this, SPHERE_BONE(this));
            Vec3f& pos = SPHERE_POS(this);
            pos.y += 0.1f;
            if (!emitter) emitter = (U32)ParticleEmitter__Create(effect, &SPHERE_POS(this), 0, 0, 0, 0, 0, 0, -1);
            if (Weapon__IsHidden(weapon) && emitter) {
                ParticleEmitter__Kill((void*)emitter);
                emitter = 0;
            }
        } else if (!CFighter__IsWeaponEnabled(this)) {
            FreeActors(parts);
        }
    } else {
        if (emitter) {
            ParticleEmitter__Kill((void*)emitter);
            emitter = 0;
        }
        FreeActors(parts);
    }
}

extern "C" {
// Adds a weapon of this type, or one more shot of it.
void CFighter__AddWeapon(CFighter* self, int type) { WeaponInventory__Add((char*)&self->weapons, type); }

// Selects the weapon of this type; returns the Weapon, 0 if the fighter does not have it.
int CFighter__SelectWeapon(CFighter* self, int type) { return WeaponInventory__Select(&self->weapons, type); }

int CFighter__IsWeaponEnabled(CFighter* self) { return self->unk_780; }

// Shows or hides the selected weapon. Only an enabled melee weapon hits.
void CFighter__EnableWeapon(CFighter* self, int enable)
{
    self->unk_780 = enable;
    Weapon* weapon = SelectedWeapon(self);
    if (weapon) {
        if (enable) Weapon__Show((char*)weapon);
        else Weapon__Hide((char*)weapon);
    }
}

// Fires the selected weapon in the next update. target may be 0; power is a factor of the speed of the weapon.
void CFighter__FireWeapon(CFighter* self, Vec3f* target, int straightUp, float power)
{
    if (target) {
        self->fireTarget = *target;
        self->hasFireTarget = 1;
    } else {
        self->fireTarget.Set(0.0f, 0.0f, 0.0f);
        self->hasFireTarget = 0;
    }
    self->firePower = power;
    self->firePending = 1;
    self->fireStraightUp = straightUp;
}

// Position of the part that holds the weapon.
Vec3f CFighter__GetWeaponPos(CFighter* self) { return GetWeaponPos(SelectedWeapon(self), self, self->fireBone, 0); }

void CFighter__SetWeaponHand(CFighter* self, int right)
{
    if (right) self->fireBone = kPartHandRight;
    else self->fireBone = kPartHandLeft;
}

void CFighter__SetWeaponMouth(CFighter* self) { self->fireBone = kPartMouth; }

void CFighter__SetWeaponJaw(CFighter* self) { self->fireBone = kPartJaw; }

void CFighter__SetWeaponHead(CFighter* self) { self->fireBone = kPartHead; }

void CFighter__SetWeaponSrlacTenticle(CFighter* self) { self->fireBone = kPartTenticle; }

int CFighter__OwnSaveSize(CFighter* self) { return sizeof(FighterRecord); }
}

int CFighter::Actor_v22() { return CFighter__OwnSaveSize(this) + CMover::Actor_v22(); }

int CFighter::Actor_v23(void* data, int save)
{
    FighterRecord* record = (FighterRecord*)data;
    if (save) {
        record->magic = FighterRecord::kMagic;
        record->firePower = firePower;
        record->weaponType = WeaponInventory__GetCurrentType(&weapons);
        record->fireBone = fireBone;
        record->weaponEnabled = unk_780;
        record->disableOnHit = unk_784;
        record->firePending = firePending;
        record->fireStraightUp = fireStraightUp;
        record->fireTarget = fireTarget;
        record->hasFireTarget = hasFireTarget;
    } else {
        firePower = record->firePower;
        fireBone = record->fireBone;
        unk_780 = record->weaponEnabled;
        unk_784 = record->disableOnHit;
        firePending = record->firePending;
        fireStraightUp = record->fireStraightUp;
        fireTarget = record->fireTarget;
        hasFireTarget = record->hasFireTarget;
        WeaponInventory__Select(&weapons, record->weaponType);
    }
    CMover::Actor_v23((char*)record + CFighter__OwnSaveSize(this), save);
    return CFighter::Actor_v22();
}

// CFighter::GetTypeName. As a member it would emit the vtables here.
extern "C" const char* CFighter__GetTypeName(CFighter* self) { return "Fighter"; }

// One of the piranhas that chase this fighter gives up (Fighter__PiranhaSearchForPrey allows unk_7C0 at a time, unk_7C4
// is how many there are).
extern "C" void CFighter__RemoveChaser(CFighter* self)
{
    if (self->unk_7C4 > 0) self->unk_7C4--;
}

int CFighter::Fighter_v65() { return 0; }

// A piranha has bitten it.
void CFighter::Fighter_v66() { HandleEvent(EVENT_TO_ACTORS | 0xF, 0, 0); }

void CFighter::Fighter_v67() {}
