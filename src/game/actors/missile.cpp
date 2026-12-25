// CMissile, a thrown or fired weapon in flight: how it is made, what it hits, water, and the launch and impact hooks of the weapon table.
#define OWNS_8007811C
#include "game/functions.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/floater.h"
#include "game/light.h"
#include "game/missile.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/script.h"
#include "game/water.h"
#include "game/weapons.h"
#include "game/world.h"

// WeaponDef::type, the types that this file tests, named after their models where they have one.
enum MissileType {
    kMissileDart0 = 0x0F,               // five darts, each with a second type 5 numbers higher
    kMissileDart1 = 0x10,
    kMissileDart2 = 0x11,
    kMissileDart3 = 0x12,
    kMissileDart4 = 0x13,
    kMissileDart0B = 0x14,
    kMissileDart1B = 0x15,
    kMissileDart2B = 0x16,
    kMissileDart3B = 0x17,
    kMissileDart4B = 0x18,
    kMissileMagicSphere = 0x35,
    kMissileShot41 = 0x41,              // the rest have no model, only light and particles
    kMissileShot45 = 0x45,
    kMissileShot49 = 0x49,
    kMissileShot57 = 0x57,
    kMissileShot59 = 0x59,
    kMissileShot5B = 0x5B,
    kMissileShot5C = 0x5C,
    kMissileShot5D = 0x5D,
    kMissileShot5E = 0x5E,
    kMissileShot5F = 0x5F,
    kMissileShot60 = 0x60,
    kMissileShot61 = 0x61,
    kMissileShot62 = 0x62
};

// CEnemy::phasingState
enum {
    kPhasingTransparent = 2,
    kPhasingInvisible = 4
};

// Result bits of CProtagonist::Protagonist_v35.
enum {
    kHitRemoveMissile = 1,              // it is removed without an impact
    kHitIgnored = 2                     // it flies on
};

// Where a segment meets a water surface.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    GP(void) mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

typedef void (*MissileThinkFn)(CMissile*, F32* nextPuffTime);

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern U32 lbl_80407070;                // result bit of CProtagonist::Protagonist_v29: 2, cannot be pushed
extern S32 lbl_80407084;                // CProtagonist::Protagonist_v31: 0, no reaction
extern GP(char) gShadows;
extern Vec3f lbl_803D6148;              // up

int PlayFollowingSound(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");
int SpawnEffect(const char* name, const Vec3f* pos, const Vec3f* up, int, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect__Spawn");

void CMissile__Init(CMissile* self, ModelRef* model, const MissileBodyDef* body, MissileDef* def, Weapon* weapon, CActor* owner,
                 Vec3f* position);
void CMissile__HitTarget(CMissile* self, ActorInterface* target, Vec3f* point, Vec3f* normal, Contact* contact);
void Missile__ImpactRestorePartner(CMissile* self);
void Missile__ImpactDreamBob(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit);
void Missile__ImpactExplode(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit);
void Missile__LaunchSendEvent(CMissile* self);
void Missile__LaunchPest(CMissile* self);
void Missile__LaunchPiranha(CMissile* self);
void Missile__LaunchWithLight(CMissile* self);
}

inline CRigidBody::~CRigidBody() {}
inline CWeapon::~CWeapon() {}

static inline Flags operator~(const Flags& f) { Flags r; r.v = ~f.v; return r; }
static inline ActorInterface* Interface(const CActor* actor) { return (ActorInterface*)actor->collision; }
static inline int WeaponType(const CMissile* missile) { return missile->weapon->def->type; }
static inline bool HasType(const CActor* actor, int type) { return WeaponType((const CMissile*)actor) == type; }
static inline int IsDead(const CActor* actor)
{
    int dead = 0;
    if (actor->dying && actor->holdCount <= 0) dead = 1;
    return dead;
}

CMissile::CMissile() : CWeapon(kClass_Missile[0])
{
    path.active = 0;
    hitLayers.v = 0;
    category |= kLayer00000001.Plus(kLayer01000000).Plus(kLayer02000000);
    emitter = 0;
    shadow = 0;
    sound = 0;
    CMissile__Init(this, 0, 0, 0, 0, 0, 0);
}

// With a shadow as wide as the model if the definition wants one.
CMissile::CMissile(ModelRef* model, const MissileBodyDef* body, MissileDef* def, Weapon* weapon, CActor* owner, Vec3f* position)
    : CWeapon(kClass_Missile[0])
{
    path.active = 0;
    hitLayers.v = 0;
    category |= kLayer00000001.Plus(kLayer01000000).Plus(kLayer02000000);
    emitter = 0;
    carried = 0;
    sound = 0;
    CMissile__Init(this, model, body, def, weapon, owner, position);
    shadow = 0;
    if (def->shadowRadius != 0.0f) {
        float width = model->model->radius + model->model->radius;
        shadow = Render__CreateProjectedObject(gShadows, gWorld->shadowTexture, (char*)&pos, (char*)&rot, width, width, &ts->alpha, 0, 0,
                                               5.0f, 20.0f, 25.0f, 0.0f, 0.06f);
        Render__SetShadowFadeStart(gShadows, shadow, 0.8f);
    }
}

CMissile::~CMissile()
{
    if (shadow) Render__DeleteShadow(gShadows, (int*)&shadow);
    if (emitter) {
        ParticleEmitter__Kill((void*)emitter);
        emitter = 0;
    }
    if (trailLight) {
        LightMgr__RemoveDynamicLight((char*)&lbl_803D617C, (char*)trailLight);
        if (trailLight) delete trailLight;
        trailLight = 0;
    }
    CMissile__StopFlySound((char*)this);
}

// Setup of a new missile. Its hitLayers are the layers that it passes through. If lbl_80404F7C is set, that is the owner of this one
// missile.
void CMissile__Init(CMissile* self, ModelRef* model, const MissileBodyDef* body, MissileDef* def, Weapon* weapon, CActor* owner,
                 Vec3f* position)
{
    self->CWeapon::Setup(model, body, weapon);
    self->def = def;
    self->startTime = gTime.time;
    self->endTime = def ? self->startTime + def->life : 0.0f;
    self->nextPuffTime = 0.0f;
    if (lbl_80404F7C) {
        self->owner = lbl_80404F7C;
        self->ignoreActor = lbl_80404F7C;
        lbl_80404F7C = 0;
    } else {
        self->owner = owner;
        self->ignoreActor = owner;
    }
    self->path.active = 0;
    self->pos = *position;
    self->lastPosition = self->pos;
    self->unk_3E0.Zero();
    self->target = 0;
    self->spinAngles.Zero();
    self->unk_3D8 = 1;
    self->waterHeight = 0.0f;
    self->trailLight = 0;
    self->hasOwnDamage = 0;
    self->stopSpin = 0;
    self->skipImpact = 0;
    self->dead = 0;
    self->hit = 0;
    self->ownDamage = 0.0f;
    self->checkWater = 1;
    self->inWater = 0;
    if (self->chains) BoneChainSet__ResetAll(self->chains);
    self->includeMask = ~kLayer00000020.Plus(kLayer00000001);
    if (WeaponType(self) == -1 || WeaponType(self) == 0x4C) self->hitLayers = kLayer00001000.Plus(kLayer00000020);
    else self->hitLayers = kLayer00001000;
    self->excludeMask = self->hitLayers;
    if (self->def->onLaunch) self->def->onLaunch(self);
}

void CMissile::PlayFlySound(const char* name)
{
    PlayFollowingSound(name, this, &sound);
}

// Touched by the physics. Without a contact plane its own position counts, with an upward normal.
void CMissile::Protagonist_v33(CActor* other, Contact* contact)
{
    Vec3f point;
    Vec3f normal;
    if (Contact__GetPlane(contact, &point, &normal) == 0) {
        point = pos;
        normal = lbl_803D6148;
    }
    if (this == contact->b) Negate(normal);
    if (IsType(other, kClass_Protagonist)) CMissile__HitTarget(this, Interface(other), &point, &normal, contact);
    else CMissile__HitTarget(this, gWorldObj410, &point, &normal, contact);
}

static inline const Vec3f& Velocity(const CActor* actor) { return actor->vel; }
static inline void SetImpact(CMissile* self, Vec3f* point, Vec3f* normal, CActor* actor)
{
    self->impactPending = 1;
    self->impactPoint = *point;
    self->impactNormal = *normal;
    self->impactActor = actor;
}

// The missile hits an actor or, if the target has none, the level. An actor is told about the hit and decides whether the
// missile ends. The level stops it, unless it is slower than the breakSpeed of its definition: then it bounces.
void CMissile__HitTarget(CMissile* self, ActorInterface* target, Vec3f* point, Vec3f* normal, Contact* contact)
{
    if (self->def->flags & kWeaponIgnoreHits) return;
    CActor* actor = 0;
    if (self->dead) return;
    if (target) actor = target->ActorInterface_v05();
    if (actor) {
        if (actor == self->owner) return;
        if (WeaponType(self) == kMissileShot59 && IsType(actor, kClass_Missile) && HasType(actor, kMissileShot59)) return;
        if (WeaponType(self) == kMissileShot62 && IsType(actor, kClass_Missile) && HasType(actor, kMissileShot62)) return;
        if (IsType(actor, kClass_Enemy) &&
            (((CEnemy*)actor)->phasingState == kPhasingInvisible || ((CEnemy*)actor)->phasingState == kPhasingTransparent))
            return;
        if (WeaponType(self) == kMissileMagicSphere && !IsType(actor, kClass_Avatar) && !IsType(actor, kClass_Fighter)) return;
        if (IsType(actor, kClass_Mover)) {
            if (((CMover*)actor)->rider == self->owner) return;
        } else if (IsType(actor, kClass_Catapult)) {
            if (((CCatapult*)actor)->rider == self->owner) return;
        }
        self->hit = 1;
        S32 result = 0;
        CProtagonist* victim = (CProtagonist*)actor;
        if (self->hasOwnDamage == 1)
            victim->Protagonist_v35(self->owner, self->weapon, point, normal, self->ownDamage, self->weapon->GetForce(),
                                    (char*)&self->vel, &result, (int)contact);
        else
            victim->Protagonist_v35(self->owner, self->weapon, point, normal, self->weapon->GetDamage(), self->weapon->GetForce(),
                                    (char*)&self->vel, &result, (int)contact);
        if (result & kHitIgnored) return;
        if (result & kHitRemoveMissile) {
            self->impactPending = 0;
            CPickup* pickup = self->carried;
            if (pickup && pickup->holder) CEventDispatcher__SendTo(&gEvents, 0x4F, 0, pickup, pickup->holder);
            CMissile__Remove((char*)self);
            return;
        }
        SetImpact(self, point, normal, actor);
    } else {
        self->hit = 1;
        if (self->def->breakSpeed == 0.0f) {
            SetImpact(self, point, normal, actor);
            return;
        }
        RigidBodyInterface& body = *self;
        Vec3f pointVel = body.ActorInterface_v08(*point);
        Vec3f spinVel = pointVel - Velocity(self);
        float speed = Abs(Dot(*normal, spinVel));
        float loudSpeed = 1.5f;
        if (speed > 0.2f) {
            if (speed > loudSpeed) speed = loudSpeed;
            Actor__PlaySound3D((char*)self, (int)self->def->bounceSound, speed / loudSpeed);
        }
        if (speed < self->def->breakSpeed) return;
        SetImpact(self, point, normal, actor);
    }
}

// Copies s to d and returns the copy by value, as the original does.
static inline Vec3f SetVec(Vec3f& d, const Vec3f& s) { d.Set(s.x, s.y, s.z); return d; }

// Start of a step: the think function of the weapon, then the spin of the model. Angles are in degrees.
void CMissile::Protagonist_v25(F32 dt)
{
    CWeapon::Protagonist_v25(dt);
    impactPending = 0;
    if (def->onThink && !stopSpin) ((MissileThinkFn)def->onThink)(this, &nextPuffTime);
    if (def->flags & kWeaponSpin) {
        Bone* bone = (Bone*)Skeleton__GetBoneById(ts->skeleton, spinBone);
        Vec3f rate;
        SetVec(rate, def->record->spinRate);
        spinAngles = spinAngles + rate * gTime.dt;
        const Vec3f& angles = spinAngles;
        Mtx44& out = bone->local;
        Mtx44 rotX, rotY, rotZ;
        Mtx44& x = rotX;
        x.SetRotX(Rad(angles.x));
        rotY.SetRotY(Rad(angles.y));
        rotZ.SetRotZ(Rad(angles.z));
        Mtx44 xy;
        xy.Mul(x, rotY);
        out.Mul(rotZ, xy);
        Bone__MarkTransformDirty(bone);
    }
}

static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

// End of a step: looks for something between the last position and this one, so that a fast missile does not pass through
// it, then reports the impact.
void CMissile::Protagonist_v27(F32 dt)
{
    CRigidBody::Protagonist_v27(dt);
    if (!dead && !hit) {
        gCollision->pool.Rewind();
        RayHit rayHit;
        CQueryLine query;
        query.Ignore(owner);
        query.GetRay().SetSegment(lastPosition, pos);
        query.GetRay().SetMode(kRayNearest);
        query.excludeMask = hitLayers.Plus(kLayer00000020).Plus(kLayer00000001);
        if (Cast(query, rayHit)) {
            if (!rayHit.actor) CMissile__HitTarget(this, 0, &rayHit.pos, &rayHit.normal, rayHit.contact);
            else CMissile__HitTarget(this, Interface(rayHit.actor), &rayHit.pos, &rayHit.normal, rayHit.contact);
        }
    }
    if (impactPending) {
        CMissile__Impact((char*)this, &impactPoint, &impactNormal, (int)impactActor);
        impactPending = 0;
    }
}

// Before the movement: takes the carried pickup along, ends the missile when its time is over, leaves puffs, and tests
// whether the last movement went through water. Water stops the horizontal speed and halves the fall, once.
void CMissile::Actor_v14()
{
    if (dead) return;
    if (carried) {
        if (IsDead(carried) || carried->deathDelay > 0.0f) {
            CMissile__Remove((char*)this);
            return;
        }
        carried->CActor::pos = pos;
    }
    float now = gTime.time;
    if (now > endTime) {
        CMissile__Impact((char*)this, &pos, &lbl_803D6148, 0);
        return;
    }
    if (now > nextPuffTime && *def->puffEffect) {
        SpawnEffect(def->puffEffect, &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        nextPuffTime = now + def->puffInterval;
    }
    WaterHit waterHit;
    Segment move(pos, lastPosition);
    if (checkWater) {
        if (Water__CastSegment(gWater, &move, &waterHit, 0) || Water__CastSegmentPools(gSplashes, &move, &waterHit, 0) != -1) {
            Vec3f* point = &waterHit.pos;
            SplashSpawner__Spawn(gWorld->splashes, 2, point);
            Sfx__Play3DAtPos("water_splash", point, 0);
            if (def->onWater) def->onWater(this, point, &lbl_803D6148, 0);
            Vec3f* v = &vel;
            if (v->y <= 0.0f) {
                checkWater = 0;
                inWater = 1;
                waterHeight = point->y;
                v->x = 0.0f;
                v->z = 0.0f;
                v->y = v->y * 0.5f;
            } else
                inWater = 0;
        }
    }
    lastPosition = pos;
    hit = 0;
}

// A missile that does not bounce gets no reaction from the level or from actors that cannot be pushed.
int CMissile::Protagonist_v31(CActor* other, Contact* contact, int arg)
{
    if (def->breakSpeed == 0.0f) {
        if (!IsType(other, kClass_Protagonist) || (((CProtagonist*)other)->Protagonist_v29(this) & lbl_80407070)) return lbl_80407084;
    }
    return CRigidBody::Protagonist_v31(other, contact, arg);
}

ActorInterface* CMissile::ActorInterface_v18()
{
    CActor* actor = owner;
    if (!actor) return 0;
    return Interface(actor);
}

// Impact of weapon 0x1D, whose owner is an enemy: brings the partner of the enemy back if it is hidden.
void Missile__ImpactRestorePartner(CMissile* self)
{
    CActor* partner = (CActor*)CEnemy__GetPartner(self->owner);
    if (partner->ts->flags & kInstanceHidden) {
        partner->Actor_v11(0);
        CProtagonist__EnableCollision(partner);
        if (IsType(partner, kClass_Exploder)) ((CExploder*)partner)->intact = 1;
    }
}

// Impact of weapon 0x29: an effect in the dream levels, unless the missile hit an actor.
void Missile__ImpactDreamBob(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit)
{
    if (hit == 0) {
        int level = gWorld->setup->level;
        if (level == LEVEL_ST1N1 || level == LEVEL_ST1N2 || level == LEVEL_ST1N3)
            SpawnEffect("DreamBobBust", point, normal, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
}

// Impact of the weapons that explode: a blast with the force as its radius and the damage as its power, a splash if the
// missile is in water, and a shake of the camera.
void Missile__ImpactExplode(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit)
{
    BlastEvent blast;
    blast.kind = 2;
    blast.owner = WeaponType(self);     // the weapon type, not an owner
    blast.pos = self->pos;
    MissileDef* def = self->def;
    blast.innerRadius = def->force * 0.5f;
    blast.radius = def->force;
    blast.power = def->damage;
    if (self->trailLight) {
        LightMgr__RemoveDynamicLight((char*)&lbl_803D617C, (char*)self->trailLight);
        if (self->trailLight) delete self->trailLight;
        self->trailLight = 0;
    }
    Vec3f* pos = &self->pos;
    Vec3f place;
    if (self->inWater) {
        float x = pos->x, z = pos->z;
        place.x = x;
        place.y = self->waterHeight;
        place.z = z;
        SplashSpawner__Spawn(gWorld->splashes, 0, &place);
    }
    if (hit == 0) {
        int level = gWorld->setup->level;
        if (level == LEVEL_ST1N1 || level == LEVEL_ST1N2 || level == LEVEL_ST1N3)
            SpawnEffect("NMOctoDie", point, normal, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    CEventDispatcher__SendToAll(&gEvents, 0xB0000 | EVENT_BLAST, &blast, self);
    place = self->pos;
    CCameraMgr__ShakeFrom(0.6f, 0.25f, 20.0f, 3.0f, 15.0f, gCameraMgr, &place);
}

// Launch of the bolas of weapon 0x27: tells the avatars.
void Missile__LaunchSendEvent(CMissile* self)
{
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_AVATARS | 0xCA, (int)self, self, 0);
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)

// Launch of the pests of weapon 0x56: a random direction, mostly up and forward, in the frame of the owner.
void Missile__LaunchPest(CMissile* self)
{
    Vec3f dir(0.0f, 0.0f, 0.0f);
    Vec3f* p = &dir;
    p->x = RANDOM(-5.0f, 5.0f);
    p->y = RANDOM(-5.0f, 5.0f);
    p->z = RANDOM(-5.0f, 5.0f);
    p->Normalize();
    AddY(dir, 1.0f);
    AddZ(dir, 1.0f);
    dir *= 3.0f;
    self->wanderOffset = dir = dir * self->owner->rot;
    self->startTime = gTime.time;
    self->nextPuffTime = 0.0f;
}

// Launch of the piranhas of weapon 0x55: a random direction up and forward in the frame of the owner.
void Missile__LaunchPiranha(CMissile* self)
{
    Vec3f dir(0.0f, 0.0f, 0.0f);
    Vec3f* p = &dir;
    p->x = RANDOM(-5.0f, 5.0f);
    p->y = RANDOM(1.0f, 5.0f);
    p->z = RANDOM(1.0f, 5.0f);
    p->Normalize();
    dir *= 6.0f;
    self->wanderOffset = dir = dir * self->owner->rot;
    self->startTime = gTime.time;
    self->wanderTime = 0.0f;
}

static inline Light* NewLight(const ColorF& color, const Vec3f& pos)
{
    Light* light = (Light*)::operator new(sizeof(Light));
    memset(light, 0, sizeof(Light));
    light->color = color;
    light->type = kLight_Point;
    light->SetPos(pos);
    return light;
}
static inline void AddLight(CMissile* self, Light* light)
{
    LightMgr__AddDynamicLight((char*)&lbl_803D617C, light);
    self->trailLight = light;
    light->flags |= kLight_On;
}

// Launch of the weapons that shine. A dart takes its light, life and damage from the AI script of its owner, the shots
// have a fixed colour for each type.
void Missile__LaunchWithLight(CMissile* self)
{
    int type = WeaponType(self);
    if (type == kMissileDart3 || type == kMissileDart0 || type == kMissileDart2 || type == kMissileDart1 || type == kMissileDart4 ||
        type == kMissileDart4B || type == kMissileDart3B || type == kMissileDart0B || type == kMissileDart2B || type == kMissileDart1B) {
        if (ts_GetVarInt(self->owner->ts, TS_THREAD_AI, "missileHasLight") == 1) {
            float r = ts_GetVarInt(self->owner->ts, TS_THREAD_AI, "lightRGBRed") * 0.003921569f;
            float g = ts_GetVarInt(self->owner->ts, TS_THREAD_AI, "lightRGBGreen") * 0.003921569f;
            float b = ts_GetVarInt(self->owner->ts, TS_THREAD_AI, "lightRGBBlue") * 0.003921569f;
            if (r < 0.0f) r = 0.0f;
            if (g < 0.0f) g = 0.0f;
            if (b < 0.0f) b = 0.0f;
            if (r > 1.0f) r = 1.0f;
            if (g > 1.0f) g = 1.0f;
            if (b > 1.0f) b = 1.0f;
            ColorF color(r, g, b, 1.0f);
            Vec3f pos = self->pos;
            Light* light = NewLight(color, pos);
            light->SetAttenuation(0.0f, 0.0f, 0.3f);
            AddLight(self, light);
        }
        self->endTime = self->startTime + ScriptGetVariableFloat((char*)self->owner->ts, TS_THREAD_AI, "dartLife");
        self->ownDamage = ScriptGetVariableFloat((char*)self->owner->ts, TS_THREAD_AI, "fDartDamage");
        self->hasOwnDamage = 1;
        return;
    }
    if ((type >= kMissileShot5E && type <= kMissileShot61) || type == kMissileShot41) {
        ColorF color;
        switch (type) {
        case kMissileShot5E: color.Set(1.0f, 1.0f, 0.0f, 1.0f); break;
        case kMissileShot5F: color.Set(0.0f, 1.0f, 0.0f, 1.0f); break;
        case kMissileShot60: color.Set(1.0f, 0.0f, 0.0f, 1.0f); break;
        case kMissileShot61: color.Set(0.75f, 0.75f, 1.0f, 1.0f); break;
        default: color.Set(1.0f, 1.0f, 1.0f, 1.0f); break;
        }
        Vec3f pos = self->pos;
        Light* light = NewLight(color, pos);
        light->SetAttenuation(0.0f, 0.0f, 1.0f);
        AddLight(self, light);
        return;
    }
    if (type == kMissileShot45 || type == kMissileShot57 || type == kMissileShot59 || type == kMissileShot49 || type == kMissileShot5B ||
        type == kMissileShot5C || type == kMissileShot5D) {
        ColorF color;
        switch (type) {
        case kMissileShot45:
        case kMissileShot49:
        case kMissileShot5B: color.Set(0.59f, 0.92f, 0.99f, 1.0f); break;
        case kMissileShot57:
        case kMissileShot59: color.Set(0.51f, 0.86f, 0.1f, 1.0f); break;
        case kMissileShot5C: color.Set(0.93f, 0.39f, 0.97f, 1.0f); break;
        case kMissileShot5D: color.Set(1.0f, 0.65f, 0.18f, 1.0f); break;
        default: color.Set(1.0f, 1.0f, 1.0f, 1.0f); break;
        }
        Vec3f pos = self->pos;
        Light* light = NewLight(color, pos);
        light->SetAttenuation(0.0f, 0.0f, 0.5f);
        AddLight(self, light);
    }
}
