// Short members of the weapon classes: CWeapon, ProjectileWeaponDef and ProjectileWeapon.
#include "game/functions.h"
#include "game/missile.h"
#include "game/offset.h"
#include "game/unit.h"
#include "game/weapons.h"

extern "C" {
extern void* const WeaponDef__vtable[];      // vtable of WeaponDef
extern void* const ProjectileWeaponDef__vtable[];      // vtable of ProjectileWeaponDef
}

#ifndef WHOLE_UNIT      // there it is the inline one of game/inline/missile.h
UNIT_INLINE CWeapon::~CWeapon() {}
#endif

UNIT_INLINE void CWeapon::UpdateModel() { CProtagonist::Animate(0); }

UNIT_INLINE int CWeapon::GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part) { return surfaceType; }

UNIT_INLINE CActor* CWeapon::GetActor() { return this; }

static inline void CopyConstruct(WeaponDef* self, const WeaponDef& other)
{
    OFF(void* const*, self, 0x48) = WeaponDef__vtable;
    self->type = other.type;
    self->modelId = other.modelId;
    self->offset = other.offset;
    self->angles = other.angles;
    self->size = other.size;
    self->startScale = other.startScale;
    self->growRate = other.growRate;
    self->unk_34 = other.unk_34;
    self->maxCount = other.maxCount;
    self->gravity = other.gravity;
    self->flags = other.flags;
    self->excludeLayers = other.excludeLayers;
}

// Copy constructor.
extern "C" UNIT_INLINE ProjectileWeaponDef* ProjectileWeaponDef__copy_ctor(ProjectileWeaponDef* self, const ProjectileWeaponDef& other)
{
    CopyConstruct(self, other);
    OFF(void* const*, self, 0x48) = ProjectileWeaponDef__vtable;
    self->launchFrame = other.launchFrame;
    self->launchOffset = other.launchOffset;
    self->speed = other.speed;
    self->addOwnerVelocity = other.addOwnerVelocity;
    self->unk_064 = other.unk_064;
    self->body = other.body;
    self->missile = other.missile;
    self->unk_0E0 = other.unk_0E0;
    return self;
}

UNIT_INLINE int ProjectileWeaponDef::GetKind() { return kWeaponProjectile; }

UNIT_INLINE ProjectileWeapon::~ProjectileWeapon() {}

UNIT_INLINE float ProjectileWeapon::GetDamage() { return ProjectileWeapon__GetDef(this)->missile.damage; }

UNIT_INLINE float ProjectileWeapon::GetForce() { return ProjectileWeapon__GetDef(this)->missile.force; }

// The definition as the class it has in this weapon.
extern "C" UNIT_INLINE ProjectileWeaponDef* ProjectileWeapon__GetDef(ProjectileWeapon* self) { return (ProjectileWeaponDef*)(WeaponDef*)self->def; }
