// Short members of the weapon classes: CWeapon, ProjectileWeaponDef and ProjectileWeapon.
#include "game/functions.h"
#include "game/missile.h"
#include "game/offset.h"
#include "game/weapons.h"

#ifndef WHOLE_UNIT       // there they are inline in the headers
extern "C" {
extern void* const WeaponDef__vtable[];      // vtable of WeaponDef
extern void* const ProjectileWeaponDef__vtable[];      // vtable of ProjectileWeaponDef
}

#ifndef WHOLE_UNIT      // there it is the inline one of game/inline/missile.h
CWeapon::~CWeapon() {}
#endif

void CWeapon::UpdateModel() { CProtagonist::Animate(0); }

int CWeapon::GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part) { return surfaceType; }

CActor* CWeapon::GetActor() { return this; }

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
extern "C" ProjectileWeaponDef* ProjectileWeaponDef__copy_ctor(ProjectileWeaponDef* self, const ProjectileWeaponDef& other)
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

int ProjectileWeaponDef::GetKind() { return kWeaponProjectile; }

ProjectileWeapon::~ProjectileWeapon() {}

float ProjectileWeapon::GetDamage() { return ProjectileWeapon__GetDef(this)->missile.damage; }

float ProjectileWeapon::GetForce() { return ProjectileWeapon__GetDef(this)->missile.force; }

// The definition as the class it has in this weapon.
extern "C" ProjectileWeaponDef* ProjectileWeapon__GetDef(ProjectileWeapon* self) { return (ProjectileWeaponDef*)(WeaponDef*)self->def; }
#endif
