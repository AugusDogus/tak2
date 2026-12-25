// What the avatar finds around it (targets, pickups in reach), its save record, voice lines, door timer, tether and spirit
// attacks, and its named bones.
#define OWNS_80115840
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/level.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/script.h"
#include "game/world.h"

// Data of event 0x60, which asks an actor for the point that the avatar goes for, if that is not its position.
struct GripPointEvent {
    F32 x, y, z;                        // 0.1 in front of the avatar
    F32 offsetX, offsetY, offsetZ;      // 0x0C, answer, in the space of the actor

    GripPointEvent(const Vec3f& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        offsetX = 0.0f;
        offsetY = 0.0f;
        offsetZ = 0.0f;
    }
    Vec3f Offset() const { return Vec3f(offsetX, offsetY, offsetZ); }
};

// Part of the avatar in a saved game. The records of the inventory, the base class and the current mode follow it.
struct AvatarRecord {
    Vec3f camTarget;
    Vec3f center;                       // 0x0C
    Vec3f worldCenter;                  // 0x18
    Vec3f feet;                         // 0x24
    Vec3f feetOffset;                   // 0x30
    Vec3f stepPos;                      // 0x3C
    Vec3f stepVel;                      // 0x48
    Vec3f stepAngVel;                   // 0x54
    Vec3f look;                         // 0x60
    Vec3f unk_6C;
    Vec2f unk_78;
    Vec3f unk_80;
    Vec3f targetPos;                    // 0x8C
    Vec3f unk_98;
    Vec3f safePos[20];                  // 0xA4
    Vec3f carriedPos;                   // 0x194
    Mtx33 stepRot;                      // 0x1A0
    S32 powerLevel;                     // 0x1C4
    F32 unk_1C8;
    F32 health;                         // 0x1CC
    F32 maxHealth;                      // 0x1D0
    F32 yaw;                            // 0x1D4
    F32 stepYaw;                        // 0x1D8
    F32 unk_1DC;
    F32 unk_1E0;
    F32 targetYaw;                      // 0x1E4
    F32 safeYaw[20];                    // 0x1E8
    S32 tripFlags;                      // 0x238
    S32 safeUsed[20];                   // 0x23C
    S32 actors[4];                      // 0x28C, save keys of held, carried and the two after it, 0 for none
    S32 unk_29C;
    U32 isOnGround : 1;                 // 0x2A0
    U32 inWater : 1;
    U32 control : 1;
    F32 floorHeight;                    // 0x2A4
    F32 ceilingHeight;                  // 0x2A8
    F32 waterHeight;                    // 0x2AC
    RayHit groundHit;                   // 0x2B0
    AvatarUpdraft updraft;              // 0x2F4
    AvatarGoal goal;                    // 0x30C
    S32 mount;                          // 0x324, save key
    S32 noCollide;                      // 0x328, save key
    S32 unk_32C;
};
SIZE_CHECK(AvatarRecord, 0x330);

extern "C" {
int CAvatar__GetOwnSaveSize(CAvatar* self);
CActor* FindNearestAvatar(Vec3f* pos);
void CAvatar__SayStream(CAvatar* self, const char* line, unsigned flags);
void CAvatar__SayRandomLine(CAvatar* self, const char** lines, int count, S32* recent, int chance, int memory, int flags, int own);
void CAvatar__StopEagleAttack(CAvatar* self);
void CAvatar__SetPowerLevel(CAvatar* self, int level);
void CAvatar__SetHealth(CAvatar* self, float health);

void SendEvent(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
void SendEventTo(CEventDispatcher* events, int id, void* data, CActor* sender, CActor* to) asm("CEventDispatcher__SendTo");
int CreateEmitter(const char* name, Vec3f* pos, int, Vec3f* vel, int, int, int, int, int) asm("ParticleEmitter__Create");
int PlaySfx(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");       // volume and pitch are not passed
int SayStream(AvatarVoice* voice, const char* line, int priority, float volume) asm("AvatarVoice__SayStream");
int NextRandom(S32* recent, int count, int min, int max) asm("Game__GetNewRandomIntListImpl");
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");

bool DrawNearby(CAvatar* self, const TypeId* type, int kind, float range) asm("CAvatar__AttractNearby");

extern S32 lbl_80405F88;                // state of the random numbers
}

// A rectangle, a segment or a box on the ground plane, for a search in the tree of the entities.
struct SearchArea {
    S32 kind;                           // as in StageVolume
    RectXZ rect;
    Vec3f start;
    Vec3f delta;
    Aabb box;

    void Update(Aabb* from)
    {
        RectXZ& r = rect;
        switch (kind) {
        case 1: {
            const Vec3f& p = start;
            const Vec3f& d = delta;
            if (d.x >= 0.0f) { r.minX = p.x; r.maxX = p.x + d.x; }
            else { r.minX = p.x + d.x; r.maxX = p.x; }
            if (d.z >= 0.0f) { r.minZ = p.z; r.maxZ = p.z + d.z; }
            else { r.minZ = p.z + d.z; r.maxZ = p.z; }
            break;
        }
        case 2:
            Rect__SetFromAabbXZ(&r.minX, &from->lo.x);
            break;
        }
    }
    SearchArea* Updated(Aabb* from) { Update(from); return this; }
};

typedef GP(CStageEntity) EntityRef;
static inline void SetRect(RectXZ& r, float minX, float minZ, float maxX, float maxZ)
{
    r.minX = minX;
    r.minZ = minZ;
    r.maxX = maxX;
    r.maxZ = maxZ;
}
static inline S32 Count(const Array<EntityRef>& a) { return a.count; }
static inline EntityRef& At(const Array<EntityRef>& a, int i) { return a.data[i]; }

// The tree of the entities, as CCollisionMgr holds it.
struct EntityTree {
    GP(SpatialTree) root;

    // The list belongs to the tree.
    void Find(GP(EntityRef)& list, RectXZ* r, S32& count)
    {
        SpatialTree* tree = root;
        tree->results.Clear();
        tree->Query(&tree->results, r);
        count = Count(tree->results);
        list = count ? &At(tree->results, 0) : 0;
    }
    S32 Get(GP(EntityRef)& list, SearchArea& area, Aabb* box) { S32 count; Find(list, &area.Updated(box)->rect, count); return count; }
};

// The class id is read by an inline of its own here: IsType of the headers gives other code.
static inline U32 ClassId(const CStageEntity* entity) { return entity->type.value; }
static inline bool Is(const CStageEntity* entity, const TypeId* id) { return (ClassId(entity) & id->mask) == id->value; }

// CAvatar::nearbyKinds
enum {
    NEARBY_SHEEP = 1,
    NEARBY_ROPE = 2,
    NEARBY_BARREL = 4
};

extern "C" {
// Makes the list of the entities within 5 units on each axis of the ground plane, other avatars excepted. Declared with a result that
// it does not set.
int CAvatar__UpdateNearby(CAvatar* self)
{
    int count = 0;
    self->nearby.Free();
    Vec3f lo(-5.0f, -5.0f, -5.0f);
    Vec3f hi(5.0f, 5.0f, 5.0f);
    lo += self->Pos();
    hi += self->Pos();
    SearchArea area;
    area.kind = 0;
    RectXZ& rect = area.rect;
    SetRect(rect, lo.x, lo.Ref().z, hi.x, hi.z);
    Aabb* box = &area.box;
    GP(EntityRef) list;
    count = ((EntityTree*)&gCollision->entities)->Get(list, area, box);
    self->nearbyKinds = 0;
    for (int i = 0; i < count; i++) {
        if (IsType(list[i], kClass_Avatar)) continue;
        self->nearby.Add((CActor*)list[i]);
        if (IsType(list[i], kClass_Simple)) {
            switch (((CSimple*)list[i])->actorType) {
            case ACTOR_SHEEP: self->nearbyKinds |= NEARBY_SHEEP; break;
            case ACTOR_ROPE: self->nearbyKinds |= NEARBY_ROPE; break;
            case ACTOR_EXPLODINGBARREL: self->nearbyKinds |= NEARBY_BARREL; break;
            }
        }
    }
}

// Finds the best target of a class in the list of nearby actors: closer than `range` on the ground plane, less than `height`
// above or below, and less than `angle` away from the heading. `kind` is a PickupKind, DeviceKind or ActorType, negative for any.
// The score is twice the squared distance plus the angle, the lowest wins. Sets targetYaw and targetPos; the avatar faces a
// device with flag 2 from its front. With `useGrip` the grip point of the actor counts, not its position.
int CAvatar__FindTarget(CAvatar* self, const TypeId* type, int kind, CActor** out, float range, float angle, int useGrip, float height)
{
    int count = self->nearby.count;
    if (count == 0) return 0;
    Vec3f d;
    float rangeSq = range * range;
    int found = 0;
    float best = 3.39e38f;
    Vec3f pos(self->pos);
    for (int i = 0; i < count; i++) {
        CActor* actor = self->nearby[i];
        if (!Is(actor, type)) continue;
        if (kind >= 0) {
            if (Is(actor, kClass_Pickup)) {
                if (((CPickup*)actor)->kind != kind) continue;
            } else if (Is(actor, kClass_Device)) {
                if (((CDevice*)actor)->kind != kind) continue;
            } else if (Is(actor, kClass_Simple)) {
                if (((CSimple*)actor)->actorType != kind) continue;
            }
        }
        Vec3f at = actor->pos;
        if (useGrip) {
            Vec3f reach(0.0f, 0.0f, 0.1f);
            Vec3f from = self->Pos() + reach * self->Rot();
            GripPointEvent grip(from);
            SendEventTo(&gEvents, 0x60, &grip, self, actor);
            Vec3f offset = grip.Offset();
            Vec3f move = offset * actor->Rot();
            at += move;
        }
        float heading = WrapPi(self->yaw);
        d = pos - at;
        float distance = LenSqXZ(d);
        if (Abs(Y(d)) >= height) continue;
        if (distance >= rangeSq) continue;
        F32 bearing;
        Camera__TryComputeHeadingBetweenXZPoints(&pos, at.x, at.z, &bearing);
        bearing *= lbl_80406F88;
        float turn = WrapPi(bearing - heading);
        if (Abs(turn) >= angle) continue;
        if (Is(actor, kClass_Pickup)) {
            if ((((CPickup*)actor)->info->flags & kPickupNotUnderWater) && ((CPickup*)actor)->percentSubmerged > 0.0f) continue;
            actor->deathEvents |= EVENT_TO_AVATARS;
        }
        float score = distance * 2.0f + Abs(turn);
        if (found && score >= best) continue;
        best = score;
        found = 1;
        if (out) *out = actor;
        if (Is(actor, kClass_Device) && (((CDevice*)actor)->deviceType->flags & 2)) {
            Vec3f forward;
            forward = actor->rot.Fwd();
            self->targetYaw = WrapPi(Atan2(-forward.x, -forward.z));
        } else {
            self->targetYaw = bearing;
        }
        self->targetPos = at;
    }
    return found;
}
}

// RayHit with a Fill of its own: that of the header does the same with other inlines, which gives other code here.
struct LineHit : RayHit {
    static TriangleHit* BestHit(RayMeshPair* mesh)
    {
        if (!mesh->best.triangle) return 0;
        return &mesh->best;
    }
    void NoColor(Vec3f& c, float s) { ZeroVec(c); hasColor = 0; shade = s; }
    int Fill(RayShape& ray, PooledListChunk* list)
    {
        if (!list) { actor = 0; return 0; }
        U32 mode = ray.flags & kRayModeMask;
        if (mode == kRayAny) {
            int any = 1;
            actor = 0;
            if (!ray.hit) any = 0;
            return any;
        }
        if (mode == kRayAll) {
            actor = 0;
            return 1;
        }
        if (!ray.hit) { actor = 0; return 0; }
        contact = FindContact(list, ray);
        entity = contact->b;
        t = ray.t;
        pair = ray.hit;
        CollisionPair* p = pair;
        switch (p->kind) {
        case kPairRayMesh: {
            TriangleHit* h = BestHit((RayMeshPair*)p);
            actor = 0;
            pos = h->pos;
            normal = h->triangle->Normal();
            material = h->triangle->material;
            surface = h->triangle->surface;
            if (h->triangle->HasColor()) {
                hasColor = 1;
                color = h->triangle->Color();
                shade = h->triangle->Shade();
            } else {
                NoColor(Color(), 0.0f);
            }
            break;
        }
        case kPairRayObb:
            pos = ((RayObbPair*)p)->pos;
            normal = ((RayObbPair*)p)->normal;
            if (Is(entity, kClass_40000000)) {
                StaticBox* box = (StaticBox*)(ObbShape*)((RayObbPair*)p)->box;
                actor = 0;
                material = box->material;
                surface = box->surface;
            } else if (Is(entity, kClass_Protagonist)) {
                actor = (CActor*)(CStageEntity*)entity;
                material = -1;
                ActorInterface* body = (ActorInterface*)(CollisionInterface*)actor->collision;
                if (!body) surface = 0xff;
                else surface = body->ActorInterface_v11(pos, -Self(Normal()), -1);
            } else {
                actor = 0;
                material = -1;
                surface = 0xff;
            }
            break;
        case kPairRayAabb:
            pos = ((RayAabbPair*)p)->pos;
            normal = ((RayAabbPair*)p)->normal;
            actor = 0;
            material = -1;
            surface = 0xff;
            break;
        }
        return 1;
    }
};
static inline int Cast(CQueryLine& query, LineHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }
// Each Ref() is one more copy of the address, all three are needed.
static inline float LengthSq(const Vec3f& v) { return (v * v).Ref().Ref().Ref().Sum(); }
static inline Vec3f& BoxCenter(CActor* actor)
{
    ActorInterface& body = *(CSimple*)actor;
    return *((ObbShape*)body.ActorInterface_v14())->pos;
}

extern "C" {
// Draws the nearby actors of a class (`kind` as above) that are closer than `range` to a point 0.5 above the feet, if nothing is in
// between. Each one takes 0.02 s per unit longer than the one before; at most 11 in one call. Returns whether there was any.
int CAvatar__AttractNearby(CAvatar* self, const TypeId* type, int kind, float range)
{
    Vec3f d;
    Vec3f eye(self->pos);
    eye.y += 0.5f;
    Vec3f at;
    int found = 0;
    float rangeSq = range * range;
    LineHit hit;
    CQueryLine query;
    query.GetRay().SetMode(kRayAny);
    query.includeMask = kLayerC0000000;
    int count = self->nearby.count;
    int drawn = 0;
    float secondsPerUnit = 0.1f;
    for (int i = 0; i < count; i++) {
        CActor* actor = self->nearby[i];
        if (Is(actor, type)) {
            if (kind >= 0) {
                if (Is(actor, kClass_Pickup)) {
                    if (((CPickup*)actor)->kind != kind) continue;
                } else if (Is(actor, kClass_Device)) {
                    if (((CDevice*)actor)->kind != kind) continue;
                } else if (Is(actor, kClass_Simple)) {
                    if (((CSimple*)actor)->actorType != kind) continue;
                }
            }
            at = BoxCenter(actor);
            d = eye - at;
            if (LengthSq(d) < rangeSq) {
                int blocked = 0;
                if (Is(actor, kClass_Pickup) && ((CPickup*)actor)->magnetDelay > 0.0f) {
                    ((CPickup*)actor)->magnetDelay -= gTime.dt;
                    if (((CPickup*)actor)->magnetDelay > 0.0f) blocked = 1;
                    else ((CPickup*)actor)->magnetDelay = 0.0f;
                }
                if (!blocked) {
                    gCollision->pool.Rewind();
                    query.GetRay().SetSegment(eye, at);
                    blocked = Cast(query, hit);
                    if (!blocked) {
                        CFloater__SetStationary(actor, 0);
                        float distance = d.Length();
                        if (distance == 0.0f) distance = 1e-5f;
                        ((CFloater*)actor)->Floater_v56(&eye, distance * secondsPerUnit);
                        if (Is(actor, kClass_Pickup)) {
                            ((CPickup*)actor)->followingPath = 0;
                            ((CPickup*)actor)->gravity = 0.0f;
                            CPickup__SetDeathTimer((CPickup*)actor, 0.0f);
                        }
                        drawn++;
                        found = 1;
                        secondsPerUnit += 0.02f;
                    }
                }
            }
        }
        if (drawn > 10) break;
    }
    return found;
}

// Starts an animation, by its id, on the second animation player.
void CAvatar__StartOverlayAnimation(CAvatar* self, int animation, int flags)
{
    ts_Actor* ts = self->ts;
    Instance__StartAnimation2((char*)self, (char*)ts, AnimationTable__GetById(ts->animations, animation), flags | 0x100, 0, 1);
}

// Ends the animation of the second player if it is this one; a negative id ends any.
void CAvatar__StopOverlayAnimation(CAvatar* self, int animation)
{
    if (animation >= 0) {
        ts_Actor* ts = self->ts;
        AnimPlayer* player = &ts->players[1];
        Animation* wanted = (Animation*)AnimationTable__GetById(ts->animations, animation);
        if (player->current != wanted) return;
    }
    Instance__StopAnimation2((char*)(ts_Actor*)self->ts);
}

// The next power level, up to 8, with the cutscene that belongs to it.
void CAvatar__RaisePowerLevel(CAvatar* self)
{
    int level = self->powerLevel;
    if (level <= 7) CAvatar__SetPowerLevel(self, level + 1);
    CutscenePlayer__Play((char*)(CutscenePlayer*)gGame->cutscenePlayer, "shamanlevel", 0, 0, 1);
}

// Size of the avatar's own part of the save record.
int CAvatar__GetOwnSaveSize(CAvatar* self) { return sizeof(AvatarRecord); }
}

// The values computed on demand, from isOnGround on, as the array that they are in the original.
struct AvatarValues {
    enum {
        ON_GROUND = 0,
        GROUND_HIT = 1,
        FLOOR = 2,
        CEILING = 3,
        IN_WATER = 4,
        WATER = 5,
        MOUNT = 7,
        CONTROL = 9,
        GOAL = 10,
        UPDRAFT = 12
    };

    GP(LazyValueBase) values[13];

    void Get(int i, void* out) { values[i]->Get(out); }
};
static inline AvatarValues& Values(CAvatar* avatar) { return *(AvatarValues*)&avatar->isOnGround; }

int CAvatar::Actor_v22()
{
    int own = CAvatar__GetOwnSaveSize(this);
    int items = inventory->GetSaveSize();
    int base = CProtagonist::Actor_v22();
    int current = modes[mode]->GetSaveSize();
    return own + items + base + current;
}

// Saves the avatar, or restores it and sets up what depends on the state. The record of the inventory follows its own.
// After a restore the avatar stands at the first safe place. Returns the size, 0 after a restore.
int CAvatar::Actor_v23(void* data, int save)
{
    AvatarRecord* record = (AvatarRecord*)data;
    float savedHealth;
    if (save) {
        record->camTarget = camTarget;
        record->center = center;
        record->worldCenter = worldCenter;
        record->feet = feet;
        record->feetOffset = feetOffset;
        record->stepPos = stepPos;
        record->stepVel = stepVel;
        record->stepAngVel = stepAngVel;
        record->look = look;
        record->unk_6C = unk_6354;
        record->unk_78 = *(Vec2f*)unk_64E8;
        record->unk_80 = unk_64F0;
        record->targetPos = targetPos;
        record->unk_98 = unk_64C8;
        record->stepRot.Assign(stepRot);
        record->powerLevel = powerLevel;
        record->unk_1C8 = unk_1E4;
        record->health = health;
        record->maxHealth = maxHealth;
        record->yaw = yaw;
        record->stepYaw = stepYaw;
        record->unk_1DC = unk_6334;
        record->unk_1E0 = unk_6338;
        record->targetYaw = targetYaw;
        record->tripFlags = tripFlags;
        record->carriedPos = carriedPos;
        for (int i = 0; i < 20; i++) {
            record->safeUsed[i] = safeUsed[i];
            record->safeYaw[i] = safeYaw[i];
            record->safePos[i] = safePos[i];
        }
        record->actors[0] = 0;
        record->actors[1] = 0;
        record->actors[2] = 0;
        record->actors[3] = 0;
        if (held) record->actors[0] = held->saveKey;
        if (carried) record->actors[1] = carried->saveKey;
        if (unk_64DC) record->actors[2] = unk_64DC->saveKey;
        if (unk_64E0) record->actors[3] = unk_64E0->saveKey;
        S32 on;
        Values(this).Get(AvatarValues::ON_GROUND, &on);
        record->isOnGround = on;
        Values(this).Get(AvatarValues::IN_WATER, &on);
        record->inWater = on;
        Values(this).Get(AvatarValues::CONTROL, &on);
        record->control = on;
        Values(this).Get(AvatarValues::FLOOR, &record->floorHeight);
        Values(this).Get(AvatarValues::CEILING, &record->ceilingHeight);
        Values(this).Get(AvatarValues::WATER, &record->waterHeight);
        Values(this).Get(AvatarValues::GROUND_HIT, &record->groundHit);
        Values(this).Get(AvatarValues::UPDRAFT, &record->updraft);
        Values(this).Get(AvatarValues::GOAL, &record->goal);
        CActor* actor;
        Values(this).Get(AvatarValues::MOUNT, &actor);
        if (actor) record->mount = actor->saveKey;
        else record->mount = 0;
        CActor* other = (CActor*)CAvatar__GetNoCollideActor((char*)this);
        if (other) record->noCollide = other->saveKey;
        else record->noCollide = 0;
    } else {
        restoring = 1;
        camTarget = record->camTarget;
        center = record->center;
        worldCenter = record->worldCenter;
        feet = record->feet;
        feetOffset = record->feetOffset;
        stepPos = record->stepPos;
        stepVel = record->stepVel;
        stepAngVel = record->stepAngVel;
        look = record->look;
        unk_6354 = record->unk_6C;
        *(Vec2f*)unk_64E8 = record->unk_78;
        unk_64F0 = record->unk_80;
        targetPos = record->targetPos;
        unk_64C8 = record->unk_98;
        stepRot.Assign(record->stepRot);
        powerLevel = record->powerLevel;
        unk_1E4 = record->unk_1C8;
        savedHealth = record->health;
        health = savedHealth;
        maxHealth = record->maxHealth;
        yaw = record->yaw;
        stepYaw = record->stepYaw;
        unk_6334 = record->unk_1DC;
        unk_6338 = record->unk_1E0;
        targetYaw = record->targetYaw;
        tripFlags = record->tripFlags;
        carriedPos = record->carriedPos;
        for (int i = 0; i < 20; i++) {
            safeUsed[i] = record->safeUsed[i];
            safeYaw[i] = record->safeYaw[i];
            safePos[i] = record->safePos[i];
        }
        carried = 0;
    }
    char* next = (char*)record;
    next += CAvatar__GetOwnSaveSize(this);
    inventory->Save(next, save);
    next += inventory->GetSaveSize();
    if (!save) {
        if (safeUsed[0]) {
            pos = safePos[0];
            yaw = safeYaw[0];
        }
        fn_8011A864(inventory);
        Actor_v17();
        Actor_v20();
        FollowCamera__Reset(&((CWorld*)CWorld__GetInstance())->followCameras[playerIndex]);
        CActor__ResetChains(this);
        CAvatar__Kill(this, 0);
        health = savedHealth;           // the calls above change it
        restoring = save;
        return 0;
    } else {
        return CAvatar::Actor_v22();
    }
}

extern "C" {
// Sets the place where the level starts.
void CAvatar__SetStart(CAvatar* self, Vec3f* pos, float yaw)
{
    self->startPos = *pos;
    self->startYaw = yaw;
}

void CAvatar__GetStart(CAvatar* self, Vec3f* pos, F32* yaw)
{
    const Vec3f& start = self->startPos;
    pos->Set(start.x, start.y, start.z);
    *yaw = self->startYaw;
}

// The avatar that is nearest to a point, 0 if there is none.
CActor* FindNearestAvatar(Vec3f* pos)
{
    FindNearestEvent find;
    find.found = 0;
    find.range = 100000.0f;
    find.pos = *pos;
    SendEvent(&gEvents, EVENT_TO_AVATARS | EVENT_FIND_NEAREST_AVATAR, &find, 0, 0);
    return find.found;
}
}

typedef int (*AnimationRemap)(int animation);
static inline bool HasThread(const ts_Actor* ts, int thread)
{
    bool has = true;
    if (!ts->threads[thread]) has = false;
    return has;
}

extern "C" {
// Starts an animation by its number unless the avatar is dead. With `remap` the function at 0x1CC may replace it
// or forbid it, with -1. Returns whether it was started.
int CAvatar__StartAnimation(CAvatar* self, int animation, int restart, int advance, int thread, int remap)
{
    if (self->healthState > 2) return 0;
    if (remap && self->unk_1CC) {
        int other = ((AnimationRemap)self->unk_1CC)(animation);
        if (other == -1) return 0;
        animation = (U16)other;
    }
    if (!HasThread(self->ts, thread)) return 0;
    return CActor__StartAnimation(self, animation, restart, advance, thread);
}
}

static inline int Level() { return gWorld->setup->level; }
static inline bool Draw(CAvatar* self, const TypeId* type, int kind, float range) { return DrawNearby(self, type, kind, range); }
static inline bool HasFreeHand(const AvatarInventory* inventory)
{
    bool isFree = false;
    if (inventory->handItem == 0 || inventory->handItem == 5) isFree = true;
    return isFree;
}

extern "C" {
// The magnet: draws the pickups within `range`, twice as far with the stronger magnet. Live animals come from two
// thirds of that except in the river levels, a magic sphere from 1 unit and only to a free hand.
void CAvatar__AttractPickups(CAvatar* self, float range)
{
    if (self->hasStrongerMagnet) range *= 2.0f;
    bool drawn = Draw(self, kClass_Pickup, PICKUP_FEATHER, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_PURPLE_FEATHER, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_BLUE_FEATHER, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_YELLOW_FEATHER, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_DREAM_MANA, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_SPAWN_FEATHER, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_ALCHEMY_ANIMAL, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_ALCHEMY_MINERAL, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_ALCHEMY_VEGETABLE, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_ALCHEMY_SCROLL, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_MINI_DREAM_MANA, range);
    drawn |= Draw(self, kClass_Pickup, PICKUP_MINI_SPAWN_FEATHER, range);
    if (Level() != LEVEL_ST1RR1 && Level() != LEVEL_ST1RR2 && Level() != LEVEL_ST2RR3)
        drawn |= Draw(self, kClass_Pickup, PICKUP_ALCHEMY_LIVE_ANIMAL, range * 0.6666667f);
    else
        drawn |= Draw(self, kClass_Pickup, PICKUP_ALCHEMY_LIVE_ANIMAL, range);
    if (HasFreeHand(self->inventory)) drawn |= Draw(self, kClass_Pickup, PICKUP_MAGIC_SPHERE, 1.0f);
}

// Voice-over after a respawn, in 40 of 100 cases.
void PlayRespawnVoiceOver(CAvatar* self)
{
    if (self->restoring) return;
    const char* lines[9] = { "TRE0630", "SNO025", "SNO025B", "SPI0390", "MTNP145", "MTNP150", "BRDP285", "BRDP290", "BRDP300" };
    CAvatar__SayRandomLine(self, lines, 9, self->recentLinesA, 40, 9, 4, 0);
}

void PlayIdleVoiceOver(CAvatar* self)
{
    const char* lines[13] = { "GEN0790A", "GEN0790B", "GEN0790C", "GEN0800A", "GEN0800B", "GEN0800C", "GEN1025", "GEN1030A",
        "GEN1030B", "GEN1040", "GEN1041A", "GEN1041B", "CIS0191" };
    CAvatar__SayRandomLine(self, lines, 13, self->recentIdleLines, 70, 16, 0x604, 1);
}

void PlaySplatVoiceOver(CAvatar* self)
{
    const char* lines[9] = { "GEN0760A", "GEN0760B", "GEN0760C", "GEN1049A", "GEN1049B", "GEN1050A", "GEN1050B", "GEN1053A",
        "GEN1053B" };
    CAvatar__SayRandomLine(self, lines, 9, self->recentSplatLines, 40, 12, 0x604, 1);
}

// Three of the lines of PlaySplatVoiceOver, in 20 of 100 cases.
void PlayHitVoiceOver(CAvatar* self)
{
    const char* lines[3] = { "GEN0760A", "GEN0760B", "GEN0760C" };
    CAvatar__SayRandomLine(self, lines, 3, self->recentLinesC, 20, 3, 0x604, 1);
}

// Says a line with the voice of the avatar. Only bit 0 of the flags counts, it raises the priority.
void CAvatar__SayStream(CAvatar* self, const char* line, unsigned flags)
{
    int priority = 0;
    if (flags & 1) priority = 1;
    SayStream(&self->voice, line, priority, 1.0f);
}

// Says one of the lines at random in `chance` of 100 cases, none of the last `memory` ones that are kept in `recent`.
// `own`: with the voice of the avatar, otherwise as a voice-over of the level.
void CAvatar__SayRandomLine(CAvatar* self, const char** lines, int count, S32* recent, int chance, int memory, int flags, int own)
{
    if (Rand__IntInclusive(&lbl_80405F88, 100) >= chance) return;
    int kept = memory;
    if (kept > count - 1) kept = count - 1;
    int i = NextRandom(recent, kept, 0, count - 1);
    if (!own) CWorld__PlayVoiceOver(gWorld, lines[i], flags);
    else CAvatar__SayStream(self, lines[i], flags);
}

// Starts the door timer. The second argument, from the script, is not used.
void CAvatar__StartDoorTimer(CAvatar* self, CActor* actor, float seconds)
{
    self->doorTime = seconds;
    self->doorTimerOn = 1;
}

// Resets it. Declared with a result that it does not set.
int CAvatar__ResetDoorTimer(CAvatar* self)
{
    self->unk_673C = -1;
    self->doorTimerOn = 0;
    self->unk_6734 = 0.0f;
}
}

const char* CAvatar::GetTypeName() { return "Avatar"; }

extern "C" {
// The avatar took `taken` into its hand: the other pickups whose unk_63C is set have at most 5 seconds left.
void fn_80118F90(CAvatar* self, CActor* taken)
{
    for (ActorListNode* node = gActorMgr->all.head; node; node = gActorMgr->all.Next(node)) {
        CActor* actor = node->actor;
        if (actor && IsType(actor, kClass_Pickup) && actor != taken && ((CPickup*)actor)->unk_63C) CPickup__SetDeathTimer((CPickup*)actor, 5.0f);
    }
}

// Draws the tether from the right hand to tetherTarget, 0.8 higher at a fighter: a strip 0.04 wide that faces the camera.
void CAvatar__UpdateTether(CAvatar* self)
{
    CActor* target = self->tetherTarget;
    if (!self->tether || !target || !SwooshStreak__IsActive((U32)self->tether)) return;
    Vec3f hand, end;
    U8 bone;
    CActor__GetBoneMatrix(self, "handright", &bone);
    hand = BoneWorldPosition(self, bone);
    end = target->pos;
    if (IsType(target, kClass_Fighter)) end.y += 0.8f;
    Vec3f along = hand - end;
    Vec3f toCamera = ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->pos - hand;
    Vec3f side = Cross(along, toCamera);
    side.Normalize();
    side *= 0.02f;
    Vec3f a;
    Vec3f b;
    a = hand + side;
    b = hand - side;
    SwooshStreak__SetPoint((int)self->tether, 0, &a, &b);
    a = end + side;
    b = end - side;
    SwooshStreak__SetPoint((int)self->tether, 1, &a, &b);
}

// Hides the tether.
void CAvatar__HideTether(CAvatar* self)
{
    char* tether = self->tether;
    if (tether) SwooshStreak__Stop((unsigned)tether, 1);
}

// Gets onto a creature or into a vehicle.
void CAvatar__MountRide(CAvatar* self, CActor* mount)
{
    CActor* value = mount;
    self->mount->Set(&value);
    S32 onGround = 0;
    self->isOnGround->Set(&onGround);
}

// Starts the breath of the spirit dragon at a place.
void CAvatar__StartDragonAttack(CAvatar* self, Vec3f* pos, Vec3f* vel)
{
    if (self->spiritEmitter) ParticleEmitter__Kill((U32)self->spiritEmitter);
    S32* sound = &self->spiritSounds[0];
    self->spiritEmitter = (char*)CreateEmitter("SADragon", pos, 0, vel, 1, 0, 0, 0, -1);
    PlaySfx("fire_breath", self, 0);
    if (self->spiritSounds[0]) SfxLoop__Stop(sound);
    PlaySfx("fire_breath_loop", self, sound);
    sound = &self->spiritSounds[1];
    if (self->spiritSounds[1]) SfxLoop__Stop(sound);
    PlaySfx("fire_breath_rumble_loop", self, sound);
}

// Ends it.
void CAvatar__StopDragonAttack(CAvatar* self)
{
    char* emitter = self->spiritEmitter;
    if (emitter) {
        ParticleEmitter__Kill((U32)emitter);
        self->spiritEmitter = 0;
    }
    if (self->spiritSounds[0]) SfxLoop__Stop(&self->spiritSounds[0]);
    if (self->spiritSounds[1]) SfxLoop__Stop(&self->spiritSounds[1]);
}

// Starts the sounds of the spirit piranhas.
void CAvatar__StartPiranhaAttack(CAvatar* self)
{
    if (self->spiritSounds[0]) SfxLoop__Stop(&self->spiritSounds[0]);
    PlaySfx("pirranha_summon_loop", self, &self->spiritSounds[0]);
    S32* sound = &self->spiritSounds[1];
    if (self->spiritSounds[1]) SfxLoop__Stop(sound);
    PlaySfx("pirranha_rumble_loop", self, sound);
}

// Stops them.
void CAvatar__StopPiranhaAttack(CAvatar* self)
{
    if (self->spiritSounds[0]) SfxLoop__Stop(&self->spiritSounds[0]);
    if (self->spiritSounds[1]) SfxLoop__Stop(&self->spiritSounds[1]);
}

// Starts the sound of the spirit eagle.
void CAvatar__StartEagleAttack(CAvatar* self)
{
    CAvatar__StopEagleAttack(self);
    PlaySfx("eagle_summon_loop", self, &self->spiritSounds[0]);
}

// Stops it.
void CAvatar__StopEagleAttack(CAvatar* self)
{
    if (self->spiritSounds[0]) SfxLoop__Stop(&self->spiritSounds[0]);
}

// Set, clear and test the flags in unk_218.
void CAvatar__SetFlags(CAvatar* self, int flags) { self->unk_218 |= flags; }

void CAvatar__ClearFlags(CAvatar* self, unsigned flags) { self->unk_218 &= ~flags; }

int CAvatar__HasFlags(CAvatar* self, int flags)
{
    if (self->unk_218 & flags) return 1;
    return 0;
}

// Looks up the bones by their names again, after a change of the model.
void CAvatar__FindBones(CAvatar* self)
{
    U8* thwark = &self->thwarkBone;
    CActor__GetBoneMatrix(self, "thwark", thwark);
    CActor__GetBoneMatrix(self, "snowboard", &self->snowboardBone);
    CActor__GetBoneMatrix(self, "barrel", &self->barrelBone);
    CActor__GetBoneMatrix(self, "kayak", &self->kayakBone);
    CActor__GetBoneMatrix(self, "dreamshaker", &self->dreamshakerBone);
    CActor__GetBoneMatrix(self, "thwark", thwark);
    CActor__GetBoneMatrix(self, "bolas", &self->bolasBone);
    CActor__GetBoneMatrix(self, "claws", &self->clawsBone);
    CActor__GetBoneMatrix(self, "bigf!2", &self->featherBone);
    CActor__GetBoneMatrix(self, "spine1", &self->spineBone);
    CActor__GetBoneMatrix(self, "head", &self->headBone);
    CActor__GetBoneMatrix(self, "handright", &self->rightHandBone);
    CActor__GetBoneMatrix(self, "footLeft", &self->leftFootBone);
    CActor__GetBoneMatrix(self, "footRight", &self->rightFootBone);
}

// Sets the power level and restores the health. From level 5 on the maximum is 1.5.
void CAvatar__SetPowerLevel(CAvatar* self, int level)
{
    self->powerLevel = level;
    if (level > 4) self->maxHealth = 1.5f;
    else self->maxHealth = 1.0f;
    CAvatar__SetHealth(self, self->maxHealth);
}
}
