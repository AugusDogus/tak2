// Weapons that fire missiles: their definition, the shot, the held weapon, and how a missile in flight is saved.
#define OWNS_80080204
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/lodbounds.h"
#include "game/missile.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"

// Weapon types with a rule of their own.
enum {
    kWeaponFirstThwark = 0x29,      // 0x29 to 0x2C, shots of the Thwark
    kWeaponLastThwark = 0x2C,
    kWeaponMagicSphere = 0x35
};

extern "C" {
extern S32 lbl_8040706C;            // CProtagonist::pushHint: 1
extern GP(char) gShadows;

int CreateShadow(char* shadows, int texture, Vec3f* pos, Mtx33* rot, float width, float length, void*, int, int, float, float,
                 float, float, float) asm("Render__CreateProjectedObject");
int SetShadowStrength(char* shadows, int shadow, float strength) asm("Render__SetShadowFadeStart");
int CreateEmitter(const char* name, Vec3f* pos, Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
int StopEmitter(U32 emitter) asm("Emitter__Deactivate");
void SendEvent(CEventDispatcher* to, int id, void* data, CActor* sender, EventHandler* receiver) asm("CEventDispatcher__Send");
void SendEventTo(CEventDispatcher* to, int id, void* data, CActor* sender, CActor* receiver) asm("CEventDispatcher__SendTo");

int CMissile__GetRecordSize(CMissile* self);
int CWeapon__GetSaveSize(CWeapon* self);
CMissile* ProjectileWeaponDef__FireMissile(ProjectileWeaponDef* def, Mtx33* rot, Vec3f* start, Vec3f* velocity, const Vec3f& angVel, CActor* owner, Weapon* weapon,
                      Vec3f* target, int keepSpeed);
void CWeapon__Launch(CWeapon* self, const Mtx33* rot, const Vec3f* pos, const Vec3f* vel, const Vec3f* angVel);
void Actor__PlaySound3D(CActor* self, const char* sound, float volume);
}

static inline void* operator new(unsigned size, int alignment) throw() { return MemAlloc(size, alignment); }

// Save record of a missile, after the one of CWeapon.
struct MissileRecord {
    F32 endTime;
    F32 startTime;
    F32 nextPuffTime;
    Vec3f lastPosition;             // 0x0C
    S32 unk_18[2];
    S32 owner;                      // 0x20, CActor::saveKey, 0 for none
    S32 unk_24;
    S32 carried;                    // 0x28, the same
    BallisticPath path;             // 0x2C
    F32 waterHeight;                // 0x68
    unsigned dead : 1;              // 0x6C
    unsigned hit : 1;
    unsigned checkWater : 1;
    unsigned inWater : 1;
};
SIZE_CHECK(MissileRecord, 0x70);

extern "C" int CMissile__GetRecordSize(CMissile* self) { return sizeof(MissileRecord); }

int CMissile::Actor_v22() { return CMissile__GetRecordSize(this) + CWeapon__GetSaveSize(this); }

// Saves or restores the missile. Restoring finds the owner and the carried pickup by their numbers and makes a new shadow and trail.
// Slot 23 of CMissile.
extern "C" int CMissile__SaveRestore(CMissile* self, MissileRecord* record, int save)
{
    record = (MissileRecord*)((char*)record + self->CWeapon::Actor_v23(record, save));
    if (save) {
        record->endTime = self->endTime;
        record->startTime = self->startTime;
        record->nextPuffTime = self->nextPuffTime;
        record->lastPosition = self->lastPosition;
        record->owner = 0;
        record->carried = 0;
        record->path = self->path;
        record->waterHeight = self->waterHeight;
        record->dead = self->dead;
        record->hit = self->hit;
        record->checkWater = self->checkWater;
        record->inWater = self->inWater;
        if (self->owner) record->owner = self->owner->saveKey;
        if (self->carried) record->carried = self->carried->saveKey;
    } else {
        self->endTime = record->endTime;
        self->startTime = record->startTime;
        self->nextPuffTime = record->nextPuffTime;
        self->lastPosition = record->lastPosition;
        self->path = record->path;
        self->waterHeight = record->waterHeight;
        self->dead = record->dead;
        self->hit = record->hit;
        self->checkWater = record->checkWater;
        self->inWater = record->inWater;
        self->owner = 0;
        self->carried = 0;
        if (record->owner) self->owner = (CActor*)CActorMgr__FindBySaveKey(record->owner);
        self->ignoreActor = self->owner;
        if (record->carried) self->carried = (CPickup*)CActorMgr__FindBySaveKey(record->carried);
        ProjectileWeaponDef* weaponDef = (ProjectileWeaponDef*)(WeaponDef*)self->weapon->def;
        MissileDef* missileDef = 0;
        if (weaponDef->GetKind() == kWeaponProjectile) missileDef = &weaponDef->missile;
        self->def = missileDef;
        self->emitter = 0;
        self->shadow = 0;
        if (missileDef->shadowRadius != 0.0f) {
            Model* model = (Model*)weaponDef->modelId;
            float size = model->radius + model->radius;
            self->shadow = (void*)CreateShadow(gShadows, gWorld->shadowTexture, &self->pos, &self->rot, size, size, 0, 0, 0,
                                              5.0f, 20.0f, 25.0f, 0.0f, 0.06f);
            SetShadowStrength(gShadows, (int)self->shadow, 0.8f);
        }
        if (self->def->trailEmitter) self->emitter = CreateEmitter(self->def->trailEmitter, &self->pos, &self->vel, 0, 0, 0, 0, 0, -1);
    }
    return self->CMissile::Actor_v22();
}

// Slot 4 of CMissile, GetTypeName.
extern "C" const char* CMissile__GetTypeName(CMissile* self) { return "Missile"; }

ProjectileWeaponDef::ProjectileWeaponDef() {}

ProjectileWeaponDef::~ProjectileWeaponDef() {}

Weapon* ProjectileWeaponDef::Create() { return new (8) ProjectileWeapon(this); }

static inline Vec3f Copy(Vec3f& to, const Vec3f& from)
{
    float x = from.x, y = from.y, z = from.z;
    to.x = x;
    to.y = y;
    to.z = z;
    return to;
}

// Copies the projectile data of the weapon table and looks up the surface type.
void ProjectileWeaponDef::InitRecord(void* data)
{
    ProjectileRecord* record = (ProjectileRecord*)data;
    launchFrame = record->launchFrame;
    Copy(launchOffset, record->launchOffset);
    speed = record->speed;
    addOwnerVelocity = record->addOwnerVelocity;
    Copy(unk_064, record->unk_18);
    unk_0E0 = record->unk_98;
    body.density = record->density;
    body.surface = CSurfaceTable__FindType(gSurfaces, record->surface, -1);
    missile.life = record->life;
    missile.breakSpeed = record->breakSpeed;
    missile.damage = record->damage;
    missile.force = record->force;
    *(Vec2f*)&missile.shadowRadius = Vec2f(record->shadowRadius, record->unk_28);
    missile.unk_18 = record->unk_2C;
    missile.puffEffect = record->puffEffect;
    missile.trailEmitter = record->trailEmitter;
    missile.puffInterval = record->puffInterval;
    missile.hitEffect = record->hitEffect;
    missile.muzzleEffect = record->muzzleEffect;
    missile.blockEffect = record->blockEffect;
    missile.fireSound = record->fireSound;
    missile.flySound = record->flySound;
    missile.bounceSound = record->bounceSound;
    missile.hitSound = record->hitSound;
    missile.unk_44 = record->unk_80;
    missile.unk_48 = record->unk_84;
    missile.onLaunch = record->onLaunch;
    missile.onImpact = record->onImpact;
    missile.onWater = record->onWater;
    missile.onThink = record->onThink;
    missile.unk_5C = record->unk_98;
    missile.record = record;
}

// Makes a missile and sends it off. With a target its velocity is changed so that it lands there, if that is possible: with keepSpeed 0
// the height of the arc stays, with 1 the launch speed. A pickup that the avatar carries flies with the missile.
extern "C" CMissile* ProjectileWeaponDef__FireMissile(ProjectileWeaponDef* def, Mtx33* rot, Vec3f* start, Vec3f* velocity, const Vec3f& angVel, CActor* owner,
                                 Weapon* weapon, Vec3f* target, int keepSpeed)
{
    ModelRef model;
    model.model = (Model*)def->modelId;
    model.lods = 0;
    def->missile.flags = def->flags;
    CMissile* missile = new CMissile(&model, &def->body, &def->missile, weapon, owner, start);
    if (missile) {
        Vec3f vel = *velocity;
        if (def->missile.record->spinBone)
            Skeleton__FindBoneIdByName((void*)Instance__GetSkeleton((char*)(ts_Actor*)missile->ts), &missile->spinBone, def->missile.record->spinBone);
        else
            missile->spinBone = 0xff;
        missile->pushHint = lbl_8040706C;
        Vec3f from;
        if (target) {
            from = *start;
            int reached;
            if (def->type == kWeaponMagicSphere && IsType(owner, kClass_Avatar))
                reached = MathUtil__StartBallisticPathTo(&missile->path, &from, target, &vel, keepSpeed, 0, -9.8f);
            else
                reached = MathUtil__StartBallisticPathTo(&missile->path, &from, target, &vel, keepSpeed, 0, def->gravity);
            if (!reached) vel = *velocity;
        }
        Mtx33 orient;
        if (def->flags & kWeaponFixedAngles) orient.SetEuler(def->angles);
        else orient.Assign(*rot);
        CWeapon__Launch(missile, &orient, start, &vel, &angVel);
        Cast__AddProtagonist(gActorMgr, missile);
        missile->deleteWhenUnlisted = 1;
        if (IsType(owner, kClass_Avatar)) {
            CAvatar* avatar = (CAvatar*)owner;
            CActor* carried = avatar->carried;
            if (carried) {
                missile->carried = (CPickup*)carried;
                AvatarInventory__ClearHand(avatar->inventory, 0);
                missile->carried->Actor_v11(1);
                CPickup__SetStationary(missile->carried, 1);
            } else {
                AvatarInventory* inventory = avatar->inventory;
                if (inventory->defs[inventory->handItem].flags & 0x8000) AvatarInventory__ClearHand(inventory, 0);
            }
        }
        missile->ts->UpdateBounds();
    }
    if (def->missile.fireSound) Actor__PlaySound3D(missile, def->missile.fireSound, 0.75f);
    if (def->missile.flySound && *def->missile.flySound) missile->PlayFlySound(def->missile.flySound);
    if (def->missile.muzzleEffect && *def->missile.muzzleEffect)
        ParticleEffect__Spawn(def->missile.muzzleEffect, start, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (def->missile.trailEmitter && *def->missile.trailEmitter && !missile->emitter)
        missile->emitter = CreateEmitter(def->missile.trailEmitter, &missile->pos, &missile->vel, 0, 0, 0, 0, 0, -1);
    if (IsType(owner, kClass_Avatar)) SendEvent(&gEvents, EVENT_TO_ACTORS | 0x29, missile, owner, 0);
    if (missile->carried) SendEventTo(&gEvents, EVENT_TO_ACTORS | 0x73, missile, owner, missile->carried);
    return missile;
}

// With kWeaponHeldEmitter the trail emitter follows the held model; it starts switched off.
ProjectileWeapon::ProjectileWeapon(ProjectileWeaponDef* weaponDef) : Weapon(weaponDef)
{
    ProjectileWeaponDef* d = (ProjectileWeaponDef*)(WeaponDef*)def;
    if (d->missile.trailEmitter && (d->flags & kWeaponHeldEmitter)) {
        emitter = CreateEmitter(d->missile.trailEmitter, (Vec3f*)model->mtx.m[3], 0, 0, 0, 0, 0, 0, -1);
        if (emitter) StopEmitter(emitter);
    }
}

int ProjectileWeapon::TestHit(CActor* owner, RayHit* hit, RingRef<CActor>* ignore) { return 0; }

static inline const Vec3f& Velocity(const CActor* actor) { return actor->vel; }

// Moves the weapon with its holder and fires it. The missile leaves along dir, or along the barrel without one.
// It leaves only when the holder's animation is past the frame def->launchFrame (in ticks), unless *fire is set. An avatar whose Thwark is hidden
// puts a Thwark weapon away instead.
// Slot 1 of ProjectileWeapon.
extern "C" void ProjectileWeapon__Update(ProjectileWeapon* self, CActor* owner, int part, int active, Vec3f* dir, int ticks, S32* fire, float power,
                            Vec3f* target, int keepSpeed)
{
    int putAway = 0;
    S32 unused = 0;
    if (IsType(owner, kClass_Avatar) && !((CAvatar*)owner)->unk_6374) {
        CAvatar* avatar = (CAvatar*)owner;
        WeaponInventory* inventory = &avatar->weapons.inventory;
        AvatarWeapons* weapons = &avatar->weapons;
        unsigned type = WeaponInventory__GetCurrentType(inventory);
        int thwark = 0;
        if (type <= kWeaponLastThwark) thwark = type >= kWeaponFirstThwark;
        if (thwark && !CActor__IsBoneRenderable(owner, Avatar__GetThwarkBone(avatar))) {
            AvatarWeapons__Hide(weapons, 0);
            putAway = 1;
            WeaponInventory__Select(inventory, kWeaponNone);
            weapons->hand = putAway;
            return;
        }
    }
    Mtx33 barrel;
    Mtx33 rot;
    Vec3f start;
    if (!Weapon__UpdatePose(self, (char*)owner, part, &barrel, &rot, &start, ticks, (int*)&unused)) return;
    if (owner->ts->players[0].frame <= ((ProjectileWeaponDef*)(WeaponDef*)self->def)->launchFrame && !*fire) return;
    ProjectileWeaponDef* d = (ProjectileWeaponDef*)(WeaponDef*)self->def;
    Vec3f v;
    if (!dir) {
        v = barrel.Fwd();
        v.Normalize();
    } else {
        v = *dir;
        if (Abs(v.x) < 1e-7f && Abs(v.y) < 1e-7f && Abs(v.z) < 1e-7f) v.Set(0.0f, 1.0f, 0.0f);
    }
    if (d->flags & kWeaponLaunchLevel) v.SetY(0.0f);
    v += d->launchOffset;
    v *= d->speed * power;
    if (d->addOwnerVelocity) v += Velocity(owner);
    if (d->type == kWeaponMagicSphere) {
        start.y = owner->Pos().y + 0.5f;
        v *= 5.0f;
        v.SetY(0.6f);
    }
    // Bolas start a little higher.
    if (d->type == 0x27 || d->type == 0x24 || d->type == 0x25 || d->type == 0x26 || d->type == 0x28) {
        if (IsType(owner, kClass_Avatar)) {
            int guise = ((CAvatar*)owner)->inventory->guise;
            int disguised = 1;
            if (!guise) disguised = 0;
            if (disguised && guise == AVATAR_ITEM_DEAD_JUJU) {      // from a lower place
                start.y -= 0.75f;
                goto placed;
            }
        }
        start.y += 0.3f;
    placed:;
    }
    if ((unsigned)(d->type - kWeaponFirstThwark) <= kWeaponLastThwark - kWeaponFirstThwark) {
        // Throw harder upwards until the height of the target can be reached.
        float height = target->y - start.y;
        float reserve;
        do {
            float g = -d->gravity;
            reserve = v.y * v.y - (g + g) * height;
            if (reserve < 0.0f) v.y += 1.0f;
        } while (reserve < 0.0f);
    }
    ProjectileWeaponDef__FireMissile(d, &rot, &start, &v, Vec3f(0.0f, 0.0f, 0.0f), owner, self, target, keepSpeed);
    Weapon__Hide((char*)self);
}

// The missiles of this owner or weapon forget who fired them and are removed.
void ProjectileWeapon::DetachMissiles(CActor* owner, Weapon* weapon)
{
    CActorMgr* mgr = gActorMgr;
    if (!mgr) return;
    ActorList& list = mgr->protagonists;
    for (ActorListNode* node = list.head; node; node = list.Next(node)) {
        CMissile* missile = (CMissile*)(CActor*)node->actor;
        if (IsType(missile, kClass_Missile) && (missile->owner == owner || missile->weapon == weapon)) {
            missile->owner = 0;
            missile->ignoreActor = 0;
            CActor__MarkForDeath(missile, 0.0f);
            int dead = 0;
            if (missile->dying && missile->holdCount <= 0) dead = 1;
            if (dead) delete missile;
        }
    }
}
