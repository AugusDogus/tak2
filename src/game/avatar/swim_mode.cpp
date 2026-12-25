// AvatarModeSwim, the avatar in the water: start and end, the search for the water surface, the movement, the saved state and
// the settings. Also AvatarSwimState, the base of its two states.
#include "game/functions.h"
#include "math/geom.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/query.h"
#include "game/water.h"
#include "game/world.h"
#include "game/inline/avatar_helpers.h"
#include "game/inline/helpers.h"

// AvatarModeSwim::buoyancy, how the avatar is held at its depth.
enum SwimBuoyancy {
    SWIM_DIVING = 1,            // no lift, only pushed down when it is above the neutral depth
    SWIM_ENTERED = 2,           // drawn to the neutral depth from everywhere
    SWIM_FREE = 3               // drawn to the neutral depth only near the surface
};
enum { SWIM_BUOYANT = 0x2 };    // bit of SWIM_ENTERED and SWIM_FREE

// Numbers of water pools with a special meaning.
enum {
    WATER_NONE = -1,
    WATER_NO_POOL = -2          // a water surface without ripples
};

// Effects of CSplashMgr::effects.
enum {
    WATER_EFFECT_SOFT = 1,
    WATER_EFFECT_SPLASH = 2
};

// What Save writes.
struct SwimRecord {
    Vec3f thrust;
    Vec3f acceleration;         // 0x0C
    Vec3f oldSpinePos;                  // 0x18
    Vec3f unk_5A0;              // 0x24
    Vec3f anchor;               // 0x30
    Vec3f unk_5F8;              // 0x3C
    F32 forwardDrag;            // 0x48
    F32 wantedPitch;
    F32 pitch;                  // 0x50
    F32 oldPitch;
    F32 surfaceHeight;
    F32 spring;
    F32 rise;                   // 0x60
    F32 drag;
    F32 dragStartSpeedSq;
    F32 dragStopSpeedSq;
    F32 depth;                  // 0x70
    S32 state;
    S32 buoyancy;
    S32 yawInput;               // the bits of the F32
    U32 yawIsTarget : 1;        // 0x80
    U32 swimming : 1;
    U32 atSurface : 1;
    U32 dragStep : 1;
    U32 wasDragStep : 1;
};
SIZE_CHECK(SwimRecord, 0x84);

// Is the water at pos deep enough? The ground is searched from pos down, or from the height 20 down if nothing is below pos, and the
// ceiling from pos up.
int AvatarModeSwim::AcceptsStart(Vec3f* pos, float heading)
{
    F32 height = pos->y;
    S32 pool;
    CQueryXZ query;
    query.SetTop(pos->y);
    query.SetXZ(pos->x, pos->z);
    query.GetRay().SetSides(kRayHitFront);
    RayHit hit;
    gCollision->pool.Rewind();
    if (!Cast(query, hit)) {
        query.SetTop(kQueryXZHeight);
        if (!Cast(query, hit)) hit.pos = *pos;
    }
    query.SetBottom(pos->y);
    query.SetXZ(pos->x, pos->z);
    float floor = hit.pos.y;
    float ceiling = 20000.0f;
    query.GetRay().SetSides(kRayHitFront);
    gCollision->pool.Rewind();
    if (Cast(query, hit)) ceiling = hit.pos.y;
    int deep = 0;
    if (Water__FindSurfaceNear(pos, &height, &pool, 0, floor, ceiling)) {
        float ground = hit.pos.y;
        deep = height - ground >= tuning.depths->WadeEnterDepth;
    }
    if (deep) avatar->waterHeight->Set(&height);
    return deep;
}

// Puts the avatar where its spine is.
static inline void PlaceBySpine_SwimMode(CAvatar* avatar)
{
    avatar->CActor::pos = avatar->spinePos - avatar->spineOffset * avatar->rot;
}

// Puts the avatar into the water at pos, at the neutral depth, and starts to swim under water.
void AvatarModeSwim::Place(Vec3f* pos, float heading)
{
    avatar->yaw = WrapPi(heading);
    avatar->rot.SetRotY(avatar->yaw);
    avatar->CActor::pos = *pos;
    avatar->OnMoved();
    F32 height;
    avatar->waterHeight->Get(&height);
    avatar->spinePos.Set(pos->x, height - tuning.depths->NeutralSurfaceDepth, pos->z);
    PlaceBySpine_SwimMode(avatar);
    ZeroVec(avatar->vel);
    ZeroVec(avatar->angVel);
    Vec3f& a = anchor;
    a = avatar->spinePos;
    a.y = height - depth;
    diveStarted = 0;
    next = &submerged;
    next->Place(&avatar->spinePos, heading);
}

// In the water: not if the lower end of the lying body is above the surface, not where it is too shallow (WadeEnterDepth to start,
// WadeExitDepth to go on); under a ceiling that is above the water always. Out of the water: go on while the ceiling is less than
// 20 above the avatar.
int AvatarModeSwim::WantsControl()
{
    S32 wet;
    avatar->inWater->Get(&wet);
    if (wet) {
        F32 surface;
        avatar->waterHeight->Get(&surface);
        float low = avatar->rot.m[7];
        if (low > 0.0f) low *= avatar->tuning.extents->back;
        else low *= avatar->tuning.extents->front;
        if (avatar->CActor::pos.y + low > surface) return 0;
        F32 floor;
        avatar->floorHeight->Get(&floor);
        float deep = surface - floor;
        if (deep < (swimming ? tuning.depths->WadeExitDepth : tuning.depths->WadeEnterDepth)) return 0;
        F32 ceiling;
        avatar->ceilingHeight->Get(&ceiling);
        if (ceiling > surface) return 1;
    } else {
        F32 ceiling;
        avatar->ceilingHeight->Get(&ceiling);
        if (!(ceiling < avatar->CActor::pos.y + 20.0f)) return 0;
    }
    return swimming;
}

// Will the manager delete it?
static inline bool IsRemoved(const CActor* actor) { return actor->dying != 0 && actor->holdCount <= 0; }

// Takes heading and pitch from the body, looks for the water and plays the effects: a splash if the avatar falls faster than
// 1 per second, else a quiet one.
AvatarState* AvatarModeSwim::Begin()
{
    swimming = 1;
    dragStep = 0;
    AvatarInventory* inventory = avatar->inventory;
    if (inventory->defs[inventory->handItem].flags & AVATAR_ITEM_NOT_IN_WATER) AvatarInventory__ClearHand(inventory, 0);
    inventory = avatar->inventory;
    if (inventory->defs[inventory->guise].flags & AVATAR_ITEM_NOT_IN_WATER) AvatarInventory__UseItem(inventory, inventory->guise, 0, 1.0f);
    HintTable__Show(&gGame->hints, 0, 0.0f, 0);
    const Mtx33& rot = avatar->rot;
    Vec3f v;
    v = rot.Fwd();
    if (Y(v) > 0.9999f) {
        pitch = -kHalfPI;
        v = rot.Up();
        Negate(v);
    } else if (Y(v) < -0.9999f) {
        pitch = kHalfPI;
        v = rot.Up();
    } else {
        pitch = asinf(-Y(v));
    }
    avatar->yaw = Yaw(v);
    avatar->angVel.z = 0.0f;
    buoyancy = SWIM_ENTERED;
    avatar->waterHeight->Get(&surfaceHeight);
    atSurface = buoyancy == SWIM_ENTERED ||
                 (buoyancy == SWIM_FREE && surfaceHeight - avatar->spinePos.y < tuning.depths->BobThreshold);
    avatar->waterPool->Get(&pool);
    if (pool != WATER_NONE) poolLevel = Water__GetPoolLevel(gWater, pool);
    levelChange = 0.0f;
    wantedPitch = pitch;
    yawIsTarget = 0;
    yawInput = 0.0f;
    ZeroVec(thrust);
    diveStarted = 0;
    Vec3f hit;
    int pool = AvatarModeSwim__FindSurfacePoint(this, &hit);
    if (pool != WATER_NONE) {
        if (avatar->vel.y < -1.0f) {
            SplashSpawner__Spawn(gWorld->splashes, 1, &hit);
            Sfx__Play3DAtPos("g_entr_wtr", &hit, 0);
            if (pool != WATER_NO_POOL) {
                Water__SpawnSplash(gSplashes, WATER_EFFECT_SPLASH, pool, &hit, &avatar->vel);
                Water__StartRing(gSplashes, pool, hit);
            } else {
                Water__SpawnSplash(gSplashes, WATER_EFFECT_SPLASH, WATER_NO_POOL, &hit, &avatar->vel);
                Water__StartRing(gSplashes, WATER_NO_POOL, hit);
            }
        } else {
            ParticleEffect__Spawn("Jump_out", &hit, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            Sfx__Play3DAtPos("water_enter", &hit, 0);
            if (pool != WATER_NO_POOL) {
                Water__SpawnSplash(gSplashes, WATER_EFFECT_SOFT, pool, &hit, &avatar->vel);
                Water__StartRing(gSplashes, pool, hit);
            } else {
                Water__SpawnSplash(gSplashes, WATER_EFFECT_SOFT, WATER_NO_POOL, &hit, &avatar->vel);
                Water__StartRing(gSplashes, WATER_NO_POOL, hit);
            }
        }
    }
    if (avatar->vel.y < -1.0f && !IsRemoved(avatar) && avatar->deathDelay == 0.0f) {
        F32 floor;
        avatar->floorHeight->Get(&floor);
        if (Y(avatar->CActor::pos) - floor > 1.0f) {
            U32 bubbles = ParticleEmitter__Create("swim_bubbles", &avatar->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
            if (bubbles) Emitter__SetLife(bubbles, 1.0f);
        }
    }
    CEventDispatcher__Send(&gEvents, EVENT_TO_ACTORS | 0xC3, 0, avatar, 0);
    if (atSurface) next = &surface;
    else next = &submerged;
    state = next;
    state->Begin();
    return state;
}

void AvatarModeSwim::End()
{
    state->End();
    swimming = 0;
    CAvatar__SetNoCollideActor(avatar, 0);
    Vec3f hit;
    int pool = AvatarModeSwim__FindSurfacePoint(this, &hit);
    if (pool != WATER_NONE) {
        ParticleEffect__Spawn("Jump_out", &hit, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        Sfx__Play3DAtPos("water_exit", &hit, 0);
        if (pool != WATER_NO_POOL) Water__SpawnSplash(gSplashes, WATER_EFFECT_SOFT, pool, &hit, &avatar->vel);
        else Water__SpawnSplash(gSplashes, WATER_EFFECT_SOFT, WATER_NO_POOL, &hit, &avatar->vel);
    }
    buoyancy = SWIM_FREE;
}

// The surface state while the avatar is at the surface (that is what atSurface says) and no dive has begun (diveStarted).
AvatarState* AvatarModeSwim::Continue()
{
    if (!atSurface || diveStarted) next = &submerged;
    else next = &surface;
    if (next != state) {
        state->End();
        next->Begin();
        state = next;
    }
    return state;
}

extern "C" {
// How far the level of the pool has changed since AvatarModeSwim__EndStep. The next step moves the avatar with it.
void AvatarModeSwim__TrackWaterLevel(AvatarModeSwim* self)
{
    if (self->pool == WATER_NONE) return;
    S32 value;
    self->avatar->waterPool->Get(&value);
    int pool = value;
    if (pool == self->pool) self->levelChange = Water__GetPoolLevel(gWater, pool) - self->poolLevel;
}

// Start of a time step: the acceleration from the thrust in body space, less a drag that differs forward and across, and the
// lift, which is never less than minus the gravity.
void AvatarModeSwim__BeginStep(AvatarModeSwim* self)
{
    float dt = gTime.dt;
    self->oldPitch = self->pitch;
    self->oldSpinePos = self->avatar->spinePos;
    self->wasDragStep = self->dragStep;
    Vec3f v = self->avatar->stepVel;
    if (WindMgr__CollectActive(0, 1) && !IsZero(dt, 1.0f)) {
        Vec3f wind(0.0f, 0.0f, 0.0f);   // not used afterwards
        WindMgr__TransformForces(0, 0);
        WindMgr__ApplyForces(&self->oldSpinePos, &wind, 1);
    }
    v = MulRows(v, self->avatar->stepRot);
    Vec3f slowed = v * Mat33(Vec3f(self->drag, self->drag, self->forwardDrag));
    self->acceleration = self->thrust - slowed;
    self->acceleration = self->acceleration * self->avatar->stepRot;
    float depth = self->surfaceHeight - Y(self->oldSpinePos);
    float lift = 0.0f;
    if ((U32)self->buoyancy & SWIM_BUOYANT) {
        if (depth < self->tuning.depths->BobThreshold)
            lift = self->spring * (depth - self->tuning.depths->NeutralSurfaceDepth);
        else if (self->buoyancy == SWIM_ENTERED)
            lift = self->spring * (self->tuning.depths->BobThreshold - self->tuning.depths->NeutralSurfaceDepth);
        else if (depth < self->tuning.depths->SurfaceThreshold)
            lift = self->rise * (self->tuning.depths->SurfaceThreshold - depth);
    } else {
        if (depth < self->tuning.depths->NeutralSurfaceDepth)
            lift = self->spring * (depth - self->tuning.depths->NeutralSurfaceDepth);
    }
    if (lift < -self->avatar->tuning.Gravity) lift = -self->avatar->tuning.Gravity;
    AddY(self->acceleration, lift);
    AvatarSetScriptVarFloat(self->avatar, "longitudinalSpeed", Z(v), 0);
}

static inline float MaxTurnRate(const AvatarSwimTuning& tuning) { return tuning.limits->MaxTurnRate; }
static inline float MaxPitchRate(const AvatarSwimTuning& tuning) { return tuning.limits->MaxPitchRate; }
static inline void GetFlow(const CAvatar* avatar, Vec3f& flow) { avatar->waterFlow->Get(&flow); }

// A time step: turns toward the wanted heading or at the wanted rate, pitches toward the wanted pitch, and moves. When the avatar
// sinks fast it is only slowed down (AvatarModeSwim__DragStep), else half of the acceleration acts before and half after the move. The current
// of the water pulls at the velocity.
void AvatarModeSwim__Step(AvatarModeSwim* self, float dt)
{
    if (self->yawIsTarget) {
        float turn = self->yawInput - self->avatar->stepYaw;
        if (turn < -kPI) turn += kTwoPI;
        else if (turn > kPI) turn -= kTwoPI;
        float limit = MaxTurnRate(self->tuning) * dt;
        if (turn > limit) turn = limit;
        else if (turn < -limit) turn = -limit;
        self->avatar->yaw = WrapPi(self->avatar->stepYaw + turn);
        if (!IsZero(dt, turn)) self->avatar->angVel.y = turn / dt;
    } else {
        self->avatar->yaw = WrapPi(self->yawInput * dt + self->avatar->stepYaw);
        self->avatar->angVel.y = self->yawInput;
    }
    float tilt;
    if (self->wantedPitch < -kHalfPI) tilt = -kHalfPI - self->oldPitch;
    else if (self->wantedPitch > kHalfPI) tilt = kHalfPI - self->oldPitch;
    else tilt = self->wantedPitch - self->oldPitch;
    float limit = MaxPitchRate(self->tuning) * dt;
    if (tilt > limit) tilt = limit;
    else if (tilt < -limit) tilt = -limit;
    self->pitch = self->oldPitch + tilt;
    if (!IsZero(dt, tilt)) self->avatar->angVel.x = tilt / dt;
    self->avatar->rot.SetRotX(self->pitch);
    self->avatar->rot.RotateY(self->avatar->yaw);
    Vec3f step;
    self->dragStep = Y(self->avatar->stepVel) < 0.0f &&
                    AvatarModeSwim__DragStep(self, &self->avatar->stepVel, dt, &step, &self->avatar->vel, self->wasDragStep);
    if (!self->dragStep) {
        Vec3f half = self->acceleration * (dt * 0.5f);
        Vec3f v = half + self->avatar->stepVel;
        self->avatar->vel = half + v;
        step = v * dt;
    }
    if (!IsZero(dt, 1.0f)) {
        Vec3f flow;
        GetFlow(self->avatar, flow);
        Vec3f d = flow - self->avatar->stepVel;
        Vec3f pull = d * (1.0f / dt) * self->tuning.depths->CurrentViscosity;
        self->avatar->vel += pull * dt;
        step = self->avatar->vel * dt;
    }
    self->avatar->spinePos = self->oldSpinePos + step;
    AddY(self->avatar->spinePos, self->levelChange);
    PlaceBySpine_SwimMode(self->avatar);
}

// End of a time step: finds the surface again. Out of the water it is taken to be `depth` (3) above the spine, or a little more than
// SurfaceThreshold if that is larger. Also ends SWIM_DIVING when the avatar is deep enough or rises.
void AvatarModeSwim__EndStep(AvatarModeSwim* self, float dt)
{
    S32 wet;
    self->avatar->inWater->Get(&wet);
    if (wet) {
        self->avatar->waterHeight->Get(&self->surfaceHeight);
    } else {
        float y = self->avatar->spinePos.y;
        self->surfaceHeight = y + Max(self->depth, self->tuning.depths->SurfaceThreshold + 0.01f);
    }
    float depth = self->surfaceHeight - self->avatar->spinePos.y;
    if (self->buoyancy == SWIM_DIVING && (depth > self->tuning.depths->SurfaceThreshold || self->avatar->vel.y > 0.0f))
        self->buoyancy = SWIM_FREE;
    self->atSurface = self->buoyancy == SWIM_ENTERED ||
                       (self->buoyancy == SWIM_FREE && depth < self->tuning.depths->BobThreshold);
    Vec3f& a = self->anchor;
    a = self->avatar->spinePos;
    if (depth < self->depth) a.y = self->surfaceHeight - self->depth;
    self->avatar->waterPool->Get(&self->pool);
    if (self->pool != WATER_NONE) self->poolLevel = Water__GetPoolLevel(gWater, self->pool);
    self->levelChange = 0.0f;
}
}

// Loses health, cries out and sends the animation script swimCommand 3, unless the avatar is dead or was just put back. At the
// surface 3 is the jump; what the script does with it under water is not known.
void AvatarModeSwim::Hit(const Vec3f& pos, const Vec3f& dir, float speed, float damage, int kind, int a, int b)
{
    enum { HEALTH_LOW = 2, ANIM_RESPAWNED = 0x3700, SWIM_COMMAND_HIT = 3 };
    if (avatar->healthState <= HEALTH_LOW && avatar->ts->threads[0]->label != ANIM_RESPAWNED) {
        CAvatar__AdjustHealth(avatar, -damage);
        PlayHitVoiceOver(avatar);
        CActor__SetAnimScriptVarInt(avatar, "swimCommand", SWIM_COMMAND_HIT, 0);
    }
}

// Computes the four values of the avatar that describe the water around its center.
void AvatarModeSwim::ComputeWater()
{
    Vec3f flow;
    F32 floor, ceiling;
    F32 height;
    S32 pool, wet;
    avatar->floorHeight->Get(&floor);
    avatar->ceilingHeight->Get(&ceiling);
    wet = Water__FindSurfaceNear(&avatar->worldCenter, &height, &pool, &flow, floor, ceiling);
    avatar->inWater->Set(&wet);
    avatar->waterHeight->Set(&height);
    avatar->waterPool->Set(&pool);
    avatar->waterFlow->Set(&flow);
}

static inline int Cast_SwimMode(CQueryLine& query, RayHit& hit) { return hit.Fill(Self(query.GetRay()), gCollision->Find(&query)); }

// Finds the water surface above or below pos, whichever is nearer: from pos down to the floor, then from pos up to the ceiling.
// Returns 0 if there is none. With flow it also reads the current, which is painted into the colors of the ground: the color of the
// triangle up to 16 below pos, times -0.2.
int Water__FindSurfaceNear(Vec3f* pos, F32* height, S32* pool, Vec3f* flow, float floor, float ceiling)
{
    *height = -100000.0f;
    WaterHit hit;
    Segment segment;
    segment.a = *pos;
    *pool = WATER_NONE;
    int found = 0;
    segment.a.y += 0.01f;
    segment.b.Set(pos->x, floor, pos->z);
    if (Water__CastSegment(gWater, &segment, &hit, flow) ||
        (*pool = Water__CastSegmentPools(gSplashes, &segment, &hit.pos, flow)) != WATER_NONE)
        found = 1;
    *pool = Water__CastSegmentGetPool(gWater, &segment, &hit);
    if (found) *height = Y(hit.pos);
    segment.b.y = ceiling;
    segment.a.y -= 0.02f;
    int above = WATER_NONE;
    if (Water__CastSegment(gWater, &segment, &hit, flow) ||
        (above = Water__CastSegmentPools(gSplashes, &segment, &hit.pos, flow)) != WATER_NONE) {
        if (!found || !(Y(hit.pos) - pos->y >= pos->y - *height)) {
            *height = Y(hit.pos);
            *pool = above;
        }
        found = 1;
    }
    if (flow) {
        ZeroVec(*flow);
        if (found) {
            Vec3f down(0.0f, 16.0f, 0.0f);
            gCollision->pool.Rewind();
            CQueryLine query;
            SetSegment(query.GetRay(), *pos, *pos - down);
            query.includeMask = kLayerTerrain;
            query.GetRay().SetMode(RayShape::kNearest);
            RayHit ground;
            if (Cast_SwimMode(query, ground) && ground.hasColor) *flow = ground.color * -0.2f;
        }
    }
    return found;
}

// The step of an avatar that is only slowed down, by a drag that grows with the square of the speed. Returns 0 for a slow avatar,
// which takes an ordinary step: below dragStartSpeedSq, or below dragStopSpeedSq if the last step was a drag step too (goesOn).
int AvatarModeSwim__DragStep(AvatarModeSwim* self, Vec3f* start, float dt, Vec3f* step, Vec3f* vel, int goesOn)
{
    float speedSq = LenSq(*start);
    if (speedSq < self->dragStopSpeedSq || (!goesOn && speedSq < self->dragStartSpeedSq)) return 0;
    float k = sqrtf(speedSq) * self->tuning.depths->SubmergedLateralDrag * dt;
    float r = sqrtf(k + 0.25f) - 0.5f;
    if (IsZero(k, r)) return 0;
    *vel = *start * (r / k);
    *step = *vel * dt;
    return 1;
}

// Looks for a water surface up to 10 above and below the avatar. Returns the number of the pool, WATER_NO_POOL for a surface of
// CWaterMgr or WATER_NONE.
int AvatarModeSwim__FindSurfacePoint(AvatarModeSwim* self, Vec3f* pos)
{
    Vec3f top = self->avatar->CActor::pos;
    Vec3f bottom = top;
    AddY(top, 10.0f);
    bottom.y -= 10.0f;
    Segment segment(bottom, top);
    WaterHit hit;
    int found = Water__CastSegment(gWater, &segment, &hit, 0);
    int pool = WATER_NO_POOL;
    if (!found) pool = Water__CastSegmentPools(gSplashes, &segment, &hit.pos, 0);
    *pos = hit.pos;
    return pool;
}

// Size of a SwimRecord, rounded up to 16 bytes.
int AvatarModeSwim__RecordSize() { return (sizeof(SwimRecord) + 15) & ~15; }

int AvatarModeSwim::GetSaveSize() { return AvatarModeSwim__RecordSize(); }

int AvatarModeSwim::Save(void* data, int save)
{
    SwimRecord* record = (SwimRecord*)data;
    if (save) {
        record->thrust = thrust;
        record->acceleration = acceleration;
        record->oldSpinePos = oldSpinePos;
        record->unk_5A0 = unk_5A0;
        record->anchor = anchor;
        record->unk_5F8 = unk_5F8;
        record->forwardDrag = forwardDrag;
        record->wantedPitch = wantedPitch;
        record->pitch = pitch;
        record->oldPitch = oldPitch;
        record->surfaceHeight = surfaceHeight;
        record->spring = spring;
        record->rise = rise;
        record->drag = drag;
        record->dragStartSpeedSq = dragStartSpeedSq;
        record->dragStopSpeedSq = dragStopSpeedSq;
        record->depth = depth;
        record->state = AvatarModeSwim__GetStateIndex(this);
        record->buoyancy = buoyancy;
        record->yawInput = *(S32*)&yawInput;
        record->yawIsTarget = yawIsTarget;
        record->swimming = swimming;
        record->atSurface = atSurface;
        record->dragStep = dragStep;
        record->wasDragStep = wasDragStep;
    } else {
        Begin();
        AvatarModeSwim__SetStateIndex(this, record->state);
        thrust = record->thrust;
        acceleration = record->acceleration;
        oldSpinePos = record->oldSpinePos;
        unk_5A0 = record->unk_5A0;
        anchor = record->anchor;
        unk_5F8 = record->unk_5F8;
        forwardDrag = record->forwardDrag;
        wantedPitch = record->wantedPitch;
        pitch = record->pitch;
        oldPitch = record->oldPitch;
        surfaceHeight = record->surfaceHeight;
        spring = record->spring;
        rise = record->rise;
        drag = record->drag;
        dragStartSpeedSq = record->dragStartSpeedSq;
        dragStopSpeedSq = record->dragStopSpeedSq;
        depth = record->depth;
        buoyancy = record->buoyancy;
        *(S32*)&yawInput = record->yawInput;
        yawIsTarget = record->yawIsTarget;
        swimming = record->swimming;
        atSurface = record->atSurface;
        dragStep = record->dragStep;
        wasDragStep = record->wasDragStep;
    }
    return AvatarModeSwim::GetSaveSize();
}

extern "C" {
// Number of the state for the record: 0 at the surface, 1 under water.
int AvatarModeSwim__GetStateIndex(AvatarModeSwim* self)
{
    if (self->state == &self->surface) return 0;
    return 1;
}

void AvatarModeSwim__SetStateIndex(AvatarModeSwim* self, int state)
{
    self->state->End();
    switch (state) {
    case 0:
        self->next = &self->surface;
        self->state = &self->surface;
        break;
    case 1:
        self->next = &self->submerged;
        self->state = &self->submerged;
        break;
    }
    self->state->Begin();
}
}

AvatarSwimState::AvatarSwimState(CAvatar* avatar, AvatarModeSwim* mode) : AvatarState(avatar) { this->mode = mode; }

void AvatarSwimState::Begin() { CAvatar__SetInputMap(avatar, &inputs); }

void AvatarSwimState::Think() { AvatarModeSwim__TrackWaterLevel(mode); }

void AvatarSwimState::BeginStep() { AvatarModeSwim__BeginStep(mode); }

void AvatarSwimState::Step(F32 dt) { AvatarModeSwim__Step(mode, dt); }

void AvatarSwimState::EndStep(F32 dt) { AvatarModeSwim__EndStep(mode, dt); }

void AvatarSwimState::AfterSteps() {}

extern "C" {
// Registers the settings with their defaults and ranges, and selects the sets of the avatar without a power.
void AvatarSwimTuning__Register(AvatarSwimTuning* self, AvatarTuning* tuning)
{
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.WadeEnterDepth, "WadeEnterDepth", 0.7f, -2.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.WadeExitDepth, "WadeExitDepth", 0.6f, -2.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.NeutralSurfaceDepth, "NeutralSurfaceDepth", 0.5f, -2.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.BobThreshold, "BobThreshold", 0.7f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.SurfaceThreshold, "SurfaceThreshold", 1.0f, 0.0f, 5.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.NaturalFrequency, "SwimNaturalFrequency", 3.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.DampingFactor, "SwimDampingFactor", 0.7f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.TimeConstant, "SwimTimeConstant", 0.5f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.SubmergedLateralDrag, "SwimSubmergedLateralDrag", 4.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swim.CurrentViscosity, "SwimCurrentViscosity", 0.2f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.WadeEnterDepth, "JujuWadeEnterDepth", 0.7f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.WadeExitDepth, "JujuWadeExitDepth", 0.6f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.NeutralSurfaceDepth, "JujuNeutralSurfaceDepth", 0.5f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.BobThreshold, "JujuBobThreshold", 0.7f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.SurfaceThreshold, "JujuSurfaceThreshold", 1.0f, 0.0f, 5.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.NaturalFrequency, "JujuSwimNaturalFrequency", 3.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.DampingFactor, "JujuSwimDampingFactor", 0.7f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.TimeConstant, "JujuSwimTimeConstant", 0.5f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.SubmergedLateralDrag, "JujuSwimSubmergedLateralDrag", 4.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->juju.CurrentViscosity, "JujuSwimCurrentViscosity", 0.2f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swimLimits.MaxTurnRate, "SwimMaxTurnRate", 3.5f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swimLimits.MaxPitchRate, "SwimMaxPitchRate", 1.0f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swimLimits.MaxPitch, "SwimMaxPitch", 0.7f, 0.0f, 1.57f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->swimLimits.MinDragVelocity, "SwimMinDragVelocity", 10.0f, 0.0f, 30.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->fishLimits.MaxTurnRate, "SwimFishMaxTurnRate", 2.5f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->fishLimits.MaxPitchRate, "SwimFishMaxPitchRate", 1.9f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->fishLimits.MaxPitch, "SwimFishMaxPitch", 1.57f, 0.0f, 1.57f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->fishLimits.MinDragVelocity, "SwimFishMinDragVelocity", 1000.0f, 0.0f, 3000.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.WadeEnterDepth, "FrogWadeEnterDepth", 0.7f, -2.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.WadeExitDepth, "FrogWadeExitDepth", 0.6f, -2.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.NeutralSurfaceDepth, "FrogNeutralSurfaceDepth", 0.5f, -2.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.BobThreshold, "FrogBobThreshold", 0.7f, -2.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.SurfaceThreshold, "FrogSurfaceThreshold", 1.0f, -5.0f, 5.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.NaturalFrequency, "FrogSwimNaturalFrequency", 3.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.DampingFactor, "FrogSwimDampingFactor", 0.7f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.TimeConstant, "FrogSwimTimeConstant", 0.5f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.SubmergedLateralDrag, "FrogSwimSubmergedLateralDrag", 4.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(tuning, &self->frog.CurrentViscosity, "FrogSwimCurrentViscosity", 0.2f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(tuning, &self->SwimSubmergeThresholdVelociy, "SwimSubmergeThresholdVelociy", 6.0f, 0.0f, 20.0f, 0);
    self->depths = &self->swim;
    self->limits = &self->swimLimits;
}

// Changes the set of depths, 0 for the normal one. The avatar is told that its settings changed.
void AvatarSwimTuning__SetDepths(AvatarSwimTuning* self, AvatarSwimDepths* depths)
{
    if (!depths) depths = &self->swim;
    if (depths != self->depths) {
        self->depths = depths;
        CEventDispatcher__Send(&gEvents, kEventSettingsChanged, 0, 0, 0);
    }
}

// The same for the limits.
void AvatarSwimTuning__SetLimits(AvatarSwimTuning* self, AvatarSwimLimits* limits)
{
    if (!limits) limits = &self->swimLimits;
    if (limits != self->limits) {
        self->limits = limits;
        CEventDispatcher__Send(&gEvents, kEventSettingsChanged, 0, 0, 0);
    }
}
}
