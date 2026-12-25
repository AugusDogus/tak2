// The ground of the avatar in the roam mode: searching for it, the values that the mode computes on demand, and what the ground does to
// speed and sound.
#define OWNS_80138EC8
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/simple.h"

// Volumes of the sounds on one surface type.
struct SurfaceVolumes {
    F32 unk_0;
    F32 walk;
    F32 run;
    F32 unk_C;
    F32 unk_10;
};

extern "C" {
extern char lbl_80344E50[];                 // vtable of PooledListChunk
// Tables by avatar surface type, the result of AvatarRoamTuning__GetFootEffect.
extern SurfaceVolumes lbl_803A2BEC[21];
extern GP(const char) lbl_803A2F34[21];     // sounds of steps, walking
extern GP(const char) lbl_803A2F88[21];     // running
extern GP(const char) lbl_803A2FDC[21];     // landing
}

static inline int NumSamples(const AvatarRoamTuning& tuning) { return tuning.NumSurfaceSamples; }
static inline void SetSurface(AvatarModeRoam* self, int steep, int surface)
{
    self->steep = steep;
    self->surface = surface;
}
// Cross of math/geom.h gives other code.
static inline float Products(float a, float b, float c, float d) { return a * b - c * d; }
static inline void SetCrossProduct(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    float x = Products(a.y, b.z, b.y, a.z);
    float y = Products(b.x, a.z, a.x, b.z);
    float z = Products(a.x, b.y, b.x, a.y);
    r.x = x;
    r.z = z;
    r.y = y;
}
static inline Vec3f CrossProduct(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    SetCrossProduct(r, a, b);
    return r;
}
static inline void SetGroundHit(CAvatar* avatar, RayHit* hit) { avatar->groundHit->Set(hit); }

// The searches for the ground cast rays in a loop. There CCollisionMgr::Find and RayHit::Fill give other code, so these are the same with
// small changes. RayResult is a PooledListChunk that stores its vtable after the pool.
struct RayResult {
    MarkPool* pool;
    S32 prev, self, end;
    char* vtable;
    Contact* items;

    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    RayResult(MarkPool* p) { pool = p; vtable = lbl_80344E50; items = 0; }
};
SIZE_CHECK(RayResult, 0x18);
static inline PooledListChunk* NewResult(MarkPool* p)
{
    if (p) return (PooledListChunk*)new (p) RayResult(p);
    return (PooledListChunk*)new RayResult(p);
}
static inline PooledListChunk* Find(CCollisionMgr* world, CStageEntity* query)
{
    MarkPool* p = &world->pool;
    PooledListChunk* list = NewResult(p);
    if (!list) return 0;
    world->Cast(list, p, query);
    if (!list->items) {
        PoolDelete(list);
        list = 0;
    }
    return list;
}

static inline U32 ClassOf(const CStageEntity* entity) { return entity->type.value; }
static inline bool IsKind(const CStageEntity* entity, const TypeId* id) { return (ClassOf(entity) & id->mask) == id->value; }
// Two forms of the test for a protagonist, one for each search.
struct TestByMask {
    static bool Is(const CStageEntity* entity, const TypeId* id) { return IsKind(entity, id); }
};
struct TestById {
    static bool Is(const CStageEntity* entity, const TypeId* id) { return id->Is(entity->type.value); }
};
static inline TriangleHit* BestTriangle(RayMeshPair* pair)
{
    if (!pair->best.triangle) return 0;
    return &pair->best;
}
static inline Vec3f Opposite(const Vec3f& v) { return -v; }

// 0 if nothing was hit.
template <class Test> static inline int Fill(RayHit& hit, RayShape& ray, PooledListChunk* list, Test)
{
    if (!list) {
        hit.actor = 0;
        return 0;
    }
    U32 mode = ray.flags & kRayModeMask;
    if (mode == kRayAny) {
        int any = 1;
        hit.actor = 0;
        if (!ray.hit) any = 0;
        return any;
    }
    if (mode == kRayAll) {
        hit.actor = 0;
        return 1;
    }
    if (!ray.hit) {
        hit.actor = 0;
        return 0;
    }
    hit.contact = RayHit::FindContact(list, ray);
    hit.entity = hit.contact->b;
    hit.t = ray.t;
    hit.pair = ray.hit;
    CollisionPair* pair = hit.pair;
    switch (pair->kind) {
    case kPairRayMesh: {
        TriangleHit* best = BestTriangle((RayMeshPair*)pair);
        hit.actor = 0;
        hit.pos = best->pos;
        hit.normal = best->triangle->Normal();
        hit.material = best->triangle->material;
        hit.surface = best->triangle->surface;
        if (best->triangle->HasColor()) {
            hit.hasColor = 1;
            hit.color = best->triangle->Color();
            hit.shade = best->triangle->Shade();
        } else {
            hit.Color().Set(0.0f, 0.0f, 0.0f);
            hit.shade = 0.0f;
            hit.hasColor = 0;
        }
        break;
    }
    case kPairRayObb:
        hit.pos = ((RayObbPair*)pair)->pos;
        hit.normal = ((RayObbPair*)pair)->normal;
        if (IsKind(hit.entity, kClass_40000000)) {
            StaticBox* box = (StaticBox*)(ObbShape*)((RayObbPair*)pair)->box;
            hit.actor = 0;
            hit.material = box->material;
            hit.surface = box->surface;
        } else if (Test::Is(hit.entity, kClass_Protagonist)) {
            hit.actor = (CActor*)(CStageEntity*)hit.entity;
            hit.material = -1;
            ActorInterface* body = (ActorInterface*)(CollisionInterface*)hit.actor->collision;
            if (!body) hit.surface = 0xff;
            else hit.surface = body->ActorInterface_v11(hit.pos, Opposite(hit.Normal()), -1);
        } else {
            hit.actor = 0;
            hit.material = -1;
            hit.surface = 0xff;
        }
        break;
    case kPairRayAabb:
        hit.pos = ((RayAabbPair*)pair)->pos;
        hit.normal = ((RayAabbPair*)pair)->normal;
        hit.actor = 0;
        hit.material = -1;
        hit.surface = 0xff;
        break;
    }
    return 1;
}
static inline int Cast(CQueryLine& query, RayHit& hit) { return Fill(hit, query.GetRay(), Find(gCollision, &query), TestById()); }
static inline int Cast(CQueryXZ& query, RayHit& hit) { return Fill(hit, query.GetRay(), Find(gCollision, &query), TestByMask()); }
// All but the entity and the contact.
static inline void CopyHit(RayHit& to, const RayHit& from)
{
    to.actor = from.actor;
    to.pos = from.pos;
    to.normal = from.normal;
    to.material = from.material;
    to.surface = from.surface;
    to.t = from.t;
    to.pair = from.pair;
    to.hasColor = from.hasColor;
    to.shade = from.shade;
    to.color = from.color;
}

extern "C" {
// Searches the ground around a point with one downward segment for each sample direction, from `above` over the point to `below` (negative
// when it is under the point). The hit nearest to the start is left in *out. Returns 0 if there is none.
int AvatarModeRoam__FindGround(AvatarModeRoam* self, Vec3f* pos, float above, float below, RayHit* out)
{
    CQueryLine query;
    RayHit hit;
    gCollision->pool.Rewind();
    AvatarRoamState* state = OFF(GP(AvatarRoamState), self, 0x638);
    query.includeMask = *(const Flags*)state->AvatarRoamState_v28();
    query.excludeMask = kLayer0A000000;
    ActorInterface* other = OFF(GP(AvatarRoamState), self, 0x638)->AvatarState_v19();
    if (other) query.Ignore(other->ActorInterface_v05());
    out->t = 1.1f;      // more than the end of the segments
    query.ray.start.y = pos->y + above;
    query.GetRay().dir.Set(0.0f, below - above, 0.0f);
    query.GetRay().SetSides(kRayHitFront);
    query.GetRay().SetMode(kRayNearest);
    for (int i = 0; i < NumSamples(self->tuning); i++) {
        query.GetRay().Start().x = self->tuning.form->SurfaceSampleRadius * self->sampleDirections[i].y + pos->x;
        query.GetRay().Start().z = self->tuning.form->SurfaceSampleRadius * self->sampleDirections[i].x + pos->z;
        if (Cast(query, hit) && !(hit.t >= out->t)) CopyHit(*out, hit);
    }
    int found = out->t <= 1.0f;
    return found;
}

// CAvatar::groundHit: the highest hit of rays that start at the top of the avatar. Without a hit the height is -10000 and the surface 0xFF.
void AvatarModeRoam__ComputeGroundHit(AvatarModeRoam* self)
{
    gCollision->pool.Rewind();
    RayHit best;
    RayHit hit;
    CQueryXZ query;
    query.excludeMask = kLayer0A000000;
    query.Ignore(self->avatar);
    float top = self->avatar->CActor::pos.y;
    top += CAvatar__GetCenterHeight(self->avatar);
    query.SetTop(top);
    best.pos.y = -10000.0f;
    best.surface = 0xff;
    for (int i = 0; i < NumSamples(self->tuning); i++) {
        query.SetXZ(self->tuning.form->SurfaceSampleRadius * self->sampleDirections[i].y + self->avatar->CActor::pos.x,
            self->tuning.form->SurfaceSampleRadius * self->sampleDirections[i].x + self->avatar->CActor::pos.z);
        gCollision->pool.Rewind();
        if (Cast(query, hit) && !(hit.pos.y <= best.pos.y)) CopyHit(best, hit);
    }
    SetGroundHit(self->avatar, &best);
}

// CAvatar::isOnGround: the avatar is less than StepHeight above and less than CollisionBuffer below the ground.
void AvatarModeRoam__ComputeIsOnGround(AvatarModeRoam* self)
{
    RayHit hit;
    self->avatar->groundHit->Get(&hit);
    S32 onGround = 0;
    if (hit.surface != 0xff && !(hit.normal.y < 1e-6f)) {
        float y = self->avatar->CActor::pos.y + self->unk_28D8;
        AvatarRoamForm* form = self->tuning.form;
        if (!(y >= hit.pos.y + form->StepHeight) && !(y <= hit.pos.y - form->CollisionBuffer)) onGround = 1;
    }
    self->avatar->isOnGround->Set(&onGround);
}

// CAvatar::floorHeight
void AvatarModeRoam__ComputeFloorHeight(AvatarModeRoam* self)
{
    RayHit hit;
    self->avatar->groundHit->Get(&hit);
    F32 height = hit.pos.y;
    self->avatar->floorHeight->Set(&height);
}

// CAvatar::ceilingHeight: the first static thing above the center of the avatar, 10000 if there is none.
void AvatarModeRoam__ComputeCeilingHeight(AvatarModeRoam* self)
{
    gCollision->pool.Rewind();
    RayHit hit;
    hit.pos.y = 10000.0f;
    CQueryXZ query;
    query.includeMask = kLayerC0000000;
    query.Ignore(self->avatar);
    const Vec3f& center = self->avatar->worldCenter;
    query.SetBottom(center.y);
    query.SetXZ(center.x, center.z);
    hit.Fill(query.GetRay(), gCollision->Find(&query));
    F32 height = hit.pos.y;
    self->avatar->ceilingHeight->Set(&height);
}

// CAvatar::control: marks the stored value as valid, it is set elsewhere.
void AvatarModeRoam__ComputeControl(AvatarModeRoam* self) { self->control.valid = 1; }

// Changes the actor that the avatar stands on, 0 for none, and tells the old and the new one.
void AvatarModeRoam__SetGround(AvatarModeRoam* self, CActor* ground)
{
    if (ground == self->ground) return;
    CProtagonist__AttachTo(self->avatar, (CProtagonist*)ground);
    CActor* old = self->ground;
    if (old && IsType(old, kClass_Simple)) ((CSimple*)old)->ProtagonistOff(self->avatar);
    self->ground = ground;
    if (ground && IsType(ground, kClass_Simple)) ((CSimple*)ground)->Simple_v48(self->avatar, self->tuning.form->SupportMass);
}

// Takes over the plane of the ground: its normal, the height of the avatar above it, and the surface. A steep slope counts as the slick
// surface.
void AvatarModeRoam__SetGroundPlane(AvatarModeRoam* self, RayHit* hit)
{
    self->groundNormal = hit->normal;
    Vec3f* normal = &self->groundNormal;
    Vec3f offset = self->groundPos - hit->pos;
    self->unk_2830 = Dot(*normal, offset) / normal->y;
    if (self->unk_2830 < 0.0f) self->unk_2830 = 0.0f;
    if (normal->y > self->slickSlopeCos) SetSurface(self, 0, hit->surface);
    else SetSurface(self, 1, self->tuning.slickSurfaceId);
}

// Velocity of an actor at a point in world space.
void AvatarModeRoam__GetActorVelocityAt(AvatarModeRoam* self, CActor* actor, Vec3f* point, Vec3f* out)
{
    if (actor->collision) {
        *out = ((ActorInterface*)(CollisionInterface*)actor->collision)->ActorInterface_v08(*point);
    } else {
        const Vec3f& pos = actor->pos;
        float x = pos.x - point->x, y = pos.y - point->y, z = pos.z - point->z;
        const Vec3f& spin = actor->angVel;
        const F32* m = actor->rot.m;
        float spinX = spin.x * m[0] + spin.y * m[3] + spin.z * m[6];
        float spinY = spin.x * m[1] + spin.y * m[4] + spin.z * m[7];
        float spinZ = spin.x * m[2] + spin.y * m[5] + spin.z * m[8];
        *out = actor->vel + CrossProduct(Vec3f(x, y, z), Vec3f(spinX, spinY, spinZ));
    }
}

// Leaves a trampoline: the vertical speed becomes the one that a throw from the height and with the speed of the trampoline has at the
// place of the avatar. If the throw does not get that high the speed is 0, and the height of the throw is added to the place of the avatar.
void AvatarModeRoam__LeaveTrampoline(AvatarModeRoam* self)
{
    CActor* trampoline = self->oldGround;
    if (!trampoline || !IsType(trampoline, kClass_Trampoline)) return;
    F32 height, speed;
    CTrampoline__GetRebound((CTrampoline*)trampoline, &height, &speed);
    CAvatar* avatar = self->avatar;
    Vec3f& pos = self->groundPos;
    float square = speed * speed - (avatar->tuning.Gravity + avatar->tuning.Gravity) * (pos.y - height);
    if (!(square < 0.0f)) {
        if (!(avatar->vel.y < 0.0f)) self->avatar->vel.y = sqrtf(square);
        else self->avatar->vel.y = -sqrtf(square);
    } else {
        avatar->vel.y = 0.0f;
        pos.y += 0.5f * speed * speed / self->avatar->tuning.Gravity;
    }
}

// Changes the time constant and the damping of turning on surfaces whose first setting is 5 or more (probably slippery ones). On the
// ground the turn (radians) also limits the speed: 45% for more than 10 degrees below speed 1, else down to 30% at 125 degrees.
void AvatarModeRoam__AdjustSlipperyTurn(AvatarModeRoam* self, F32* timeConstant, F32* damping, int enabled, int onGround, float turn)
{
    if (enabled == 0) return;
    F32 slipperiness;
    F32 unused;
    AvatarRoamTuning__GetFriction(&self->tuning, self->oldSurface, &slipperiness, &unused);
    if (slipperiness < 5.0f) return;
    float speed = self->avatar->stepVel.Length();
    if (onGround) {
        *timeConstant = *timeConstant * 0.55f;
        *damping = 1.1f;
        float k = speed * 0.2222222238779068f;
        if (k > 1.0f) k = 1.0f;
        k += 1.0f;
        *timeConstant = *timeConstant * k;
        float angle = Abs(turn);
        float share;
        if (speed < 1.0f && angle > Rad(10.0f)) {
            share = 0.45f;
        } else {
            angle /= Rad(125.0f);
            if (angle > 1.0f) angle = 1.0f;
            angle *= angle;
            share = 1.0f - angle * 0.7f;
        }
        self->goalSpeed = self->unk_28AC * share;
        self->unk_28D0 = 0;
    } else {
        *timeConstant = *timeConstant * 0.9f;
        *damping = *damping * 0.9f;
    }
}

// Sound of a step on the surface.
void AvatarModeRoam__PlayStepSound(AvatarModeRoam* self, int surface)
{
    const char* sound;
    float volume;
    if (self->goalSpeed >= 4.0f) {
        sound = lbl_803A2F88[surface];
        volume = lbl_803A2BEC[surface].run;
    } else {
        sound = lbl_803A2F34[surface];
        volume = lbl_803A2BEC[surface].walk;
    }
    if (sound) Sound__Play3DWithSourceAndVolumePitch(sound, &self->avatar->CActor::pos, volume, 0.0f, 0);
}

// Sound of landing on the surface.
void AvatarModeRoam__PlayLandSound(AvatarModeRoam* self, int surface, float volume)
{
    const char* sound = lbl_803A2FDC[surface];
    if (sound) Sound__Play3DWithSourceAndVolumePitch(sound, &self->avatar->CActor::pos, volume, 0.0f, 0);
}
}
