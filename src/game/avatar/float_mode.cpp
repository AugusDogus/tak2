// The mode of an avatar that floats on a river: a kayak, a barrel or another float. Placing, the choice of the state, hits and crashes.
#define OWNS_80165AF4
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/query.h"
#include "game/world.h"
#include "math/geom.h"

extern template struct LazyValue<AvatarModeFloat, RayHit>;
extern template struct LazyValue<AvatarModeFloat, F32>;

enum {
    kNoSurface = 0xFF,          // RayHit::surface: nothing was hit
    kHitByWoody = 0x3F,         // kind of a hit: the spear of a woody on the river
    kAnimPlaced = 0x4900,
    kAnimCrash = 0x5000,
    kAnimWoodyHit = 0x5300
};

extern "C" {
extern char lbl_8036E748[];   // vtable of FCB_Behavior_36E748
PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int groupMask) asm("PathManager__FindPath");
}

// An FCB_Behavior_36E748, which moves the eye of the camera for a short time. The constructor of the class cannot be used here:
// its base sets the time to 0 first, and that store stays in the code.
struct CameraKick {
    F32 time;
    void* vtable;
    Vec3f offset;
    CameraKick(float t, Vec3f v) : time(t), vtable(lbl_8036E748), offset(v) {}
};
SIZE_CHECK(CameraKick, sizeof(FCB_Behavior_36E748));

// The state that runs, and the state that Begin and Continue switch to. The mode has only one: &state.
static inline AvatarState*& Current(AvatarModeFloat* mode) { return OFF(AvatarState*, mode, 0x12C); }
static inline AvatarState*& Next(AvatarModeFloat* mode) { return OFF(AvatarState*, mode, 0x130); }

AvatarModeFloat::AvatarModeFloat(CAvatar* a) : AvatarMode(a), body(a, 0), state(a, this)
{
    tuning = 0;
    available = 1;
}

// Loads the three tuning sets and takes the one of the level. A level without rivers has none.
void AvatarModeFloat::Init()
{
    AvatarFloatTuning__Register((char*)&Float, (char*)&avatar->tuning, "Float");
    AvatarFloatTuning__Register((char*)&Kayak, (char*)&avatar->tuning, "Kayak");
    AvatarFloatTuning__Register((char*)&RR3, (char*)&avatar->tuning, "RR3");
    switch (gWorld->setup->level) {
    case LEVEL_ST1RR1:
    case LEVEL_D_KUALIFIER:
        tuning = &Float;
        CActor__SetAnimScriptVarInt((char*)avatar, "bUseKayakAnims", 0, 0);
        available = 1;
        break;
    case LEVEL_ST1RR2:
    case LEVEL_D_KRASHKOURSE:
        tuning = &Kayak;
        CActor__SetAnimScriptVarInt((char*)avatar, "bUseKayakAnims", 1, 0);
        available = 1;
        break;
    case LEVEL_ST2RR3:
        tuning = &RR3;
        CActor__SetAnimScriptVarInt((char*)avatar, "bUseKayakAnims", 1, 0);
        available = 1;
        break;
    default:
        available = 0;
        break;
    }
    body.tuning = tuning;
    hit.Init(this, &AvatarModeFloat::ComputeHit);
    avatar->floatHit = &hit;
    riverDistance.Init(this, &AvatarModeFloat::ComputeRiverDistance);
    avatar->riverDistance = &riverDistance;
    state.AvatarFloatKayakState::Init();
}

// Takes over on a river. The surface of a river is a mesh whose colors give the flow; without flow the shade is 1.
int AvatarModeFloat::WantsControl()
{
    if (!available) return 0;
    RayHit surface;
    avatar->floatHit->Get(&surface);
    if (surface.surface != kNoSurface && surface.hasColor && surface.shade < 1.0f) return 1;
    return 0;
}

static inline int Cast(CQueryXZ& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

// Is there a river below the point? RayHit::hasColor is only set for a hit on a mesh, the original reads it after every hit.
int AvatarModeFloat::AcceptsStart(Vec3f* pos, float heading)
{
    if (available) {
        CQueryXZ query;
        query.SetTop(pos->y);
        query.SetXZ(pos->x, pos->z);
        query.GetRay().SetSides(kRayHitFront);
        query.includeMask = kLayer80000000;
        RayHit ground;
        gCollision->pool.Rewind();
        if (tuning->CollisionLayer) {
            CCollisionMgr__SetLayer(gCollision, 0, 0);
            CCollisionMgr__SetLayer(gCollision, tuning->CollisionLayer, 1);
        }
        int found = Cast(query, ground);
        if (tuning->CollisionLayer) {
            CCollisionMgr__SetLayer(gCollision, 0, 1);
            CCollisionMgr__SetLayer(gCollision, tuning->CollisionLayer, 0);
        }
        if (found && ground.hasColor && ground.shade < 1.0f) return 1;
    }
    return 0;
}

// Puts the avatar at rest on the surface below the point, WaterDepth above it.
void AvatarModeFloat::Place(Vec3f* pos, float heading)
{
    avatar->yaw = WrapPi(heading);
    avatar->rot.SetRotY(avatar->yaw);
    avatar->CActor::pos = *pos;
    avatar->Actor_v17();
    RayHit ground;
    CQueryXZ query;
    query.SetTop(pos->y);
    query.SetXZ(pos->x, pos->z);
    query.ray.SetSides(kRayHitFront);
    query.includeMask = kLayer80000000;
    gCollision->pool.Rewind();
    FloatingBody__CastLine((char*)&body, &ground, &query);
    avatar->CActor::pos.Set(X(ground.pos), Y(ground.pos), Z(ground.pos));
    AddY(avatar->CActor::pos, tuning->WaterDepth);
    ZeroVec(avatar->vel);
    ZeroVec(avatar->angVel);
    FloatingBody__Reset(&body);
    Next(this) = &state;
    Next(this)->Place(&avatar->CActor::pos, heading);
    AvatarModeFloat__PlayEvent(this, 0, kAnimPlaced, 0.0f);
}

void AvatarModeFloat::AvatarMode_v04() { Next(this)->AvatarState_v03(); }
void AvatarModeFloat::AvatarMode_v05() { Next(this)->AvatarState_v04(); }

AvatarState* AvatarModeFloat::Begin()
{
    AvatarState* s = &state;
    Next(this) = s;
    Current(this) = s;
    s->Begin();
    return Current(this);
}

void AvatarModeFloat::End() { Current(this)->End(); }

AvatarState* AvatarModeFloat::Continue()
{
    AvatarState* old = Current(this);
    AvatarState* next = &state;
    Next(this) = next;
    if (next != old) {
        old->End();
        Next(this)->Begin();
        Current(this) = Next(this);
    }
    return Current(this);
}

// Nothing is saved.
int AvatarModeFloat::GetSaveSize() { return 0; }
int AvatarModeFloat::Save(void* data, int save) { return AvatarModeFloat::GetSaveSize(); }

extern "C" {
// AvatarModeFloat::ComputeHit: the value of CAvatar::floatHit is the surface of the river at the avatar.
void AvatarModeFloat__ComputeHit(AvatarModeFloat* self)
{
    void* surface = FloatingBody__FindSurface(&self->body);
    self->avatar->floatHit->Set(surface);
}

// AvatarModeFloat::ComputeRiverDistance: the value of CAvatar::riverDistance is the distance along the path "ATiki",
// which follows the river, or 0 without that path.
void AvatarModeFloat__ComputeRiverDistance(AvatarModeFloat* self)
{
    F32 distance = 0.0f;
    PathManager* paths = GetPathManager();
    if (paths) {
        Path* river = FindPath(paths, "ATiki", PathManager::kAllGroups);
        if (river) {
            Path__SetMeasureHeight(river, 1);
            distance = river->GetNearestDistance(self->avatar->CActor::pos);
        }
    }
    self->avatar->riverDistance->Set(&distance);
}

// What the mode itself does after a step of the body: nothing.
void fn_80166E80(AvatarModeFloat* self) {}
}

// Adds a push that was set for 30 frames per second.
static inline void Push(AvatarModeFloat* mode, const Vec3f& push) { mode->body.force += push * 0.03333f * (1.0f / gTime.dt); }

// The spear of a woody pushes the float and hurts the avatar, unless a crash is still playing.
void AvatarModeFloat::Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power)
{
    if (kind != kHitByWoody) return;
    if (ts_GetCurrentScript((char*)(ts_Actor*)avatar->ts, 0) == kAnimCrash) return;
    const Mtx44& surface = body.surface;
    Push(this, surface.ToLocal(dir) * 5.0f);
    AvatarModeFloat__PlayEvent(this, "Float_WoodyHit", kAnimWoodyHit, tuning->RRWoodySpearDamage);
}

static inline const Vec3f& Velocity(const AvatarModeFloat* mode) { return mode->body.velocity; }
static inline int IsHard(const AvatarFloatTuning* tuning) { return tuning->HardSurface ? 1 : 0; }

extern "C" {
// What the mode itself does before a step of the body: nothing.
void fn_80167060(AvatarModeFloat* self) {}

// The float touches a surface, given by its type. Without HardSurface this is a crash: the damage depends on the type and on
// the speed along the normal, and the last letter of the effect (A, B or C) on the damage of the type alone. The camera is
// kicked away from the surface in both cases, but not by "Slow". Feathers and pickups do nothing.
void AvatarModeFloat__Crash(AvatarModeFloat* self, int surface, const Vec3f* pos, const Vec3f* normal)
{
    if (surface == CSurfaceTable__FindType(gSurfaces, "Feather", -1) || surface == CSurfaceTable__FindType(gSurfaces, "pickup", -1)) return;
    float strength = Min(Abs(Dot(*normal, Velocity(self))) / self->tuning->MaxCrashDamageSpeed, 1.0f);
    int kick = 1;
    if (!IsHard(self->tuning)) {
        if (ts_GetCurrentScript((char*)(ts_Actor*)self->avatar->ts, 0) == kAnimCrash) return;
        const char* name = "Float_Crash";
        float damage = self->tuning->CrashDamage;
        if (surface == CSurfaceTable__FindType(gSurfaces, "Wood", -1) || surface == CSurfaceTable__FindType(gSurfaces, "CamNoCollide", -1)) {
            name = "Float_Crash_Wood";
            damage = self->tuning->WoodCrashDamage;
        } else if (surface == CSurfaceTable__FindType(gSurfaces, "Stone", -1)) {
            name = "Float_Crash_Stone";
            damage = self->tuning->StoneCrashDamage;
        } else if (surface == CSurfaceTable__FindType(gSurfaces, "sand", -1)) {
            name = "Float_Crash_Sand";
            damage = self->tuning->SandCrashDamage;
        } else if (surface == CSurfaceTable__FindType(gSurfaces, "Dirt", -1)) {
            name = "Float_Crash_Dirt";
            damage = self->tuning->DirtCrashDamage;
        } else if (surface == CSurfaceTable__FindType(gSurfaces, "wetbeach", -1)) {
            name = "Float_Crash_WetBeach";
            damage = self->tuning->WetBeachCrashDamage;
        } else if (surface == CSurfaceTable__FindType(gSurfaces, "Slow", -1)) {
            name = "Float_Crash_Slow";
            damage = self->tuning->SlowCrashDamage;
            kick = 0;
        }
        int size = 'C';
        if (damage > self->tuning->MinCrashForEffect) size = 'B';
        if (damage > self->tuning->Min2CrashForEffect) size = 'A';
        char effect[100];
        sprintf(effect, "%s%c", name, size);
        AvatarModeFloat__PlayEvent(self, effect, kAnimCrash, damage * strength);
    }
    if (kick) {
        FlexibleCamera__RemoveBehaviors(&gWorld->flexibleCameras[self->avatar->playerIndex], kFCBEyeFinal8, 0.0f);
        FlexibleCamera* camera = &gWorld->flexibleCameras[self->avatar->playerIndex];
        FlexibleCamera__AddBehavior_80106BA0(camera, kFCBEyeFinal8, new CameraKick(0.125f, *normal * Min(strength, 5.0f) * -0.1f), 1.0f, 0.0f);
    }
}
}
